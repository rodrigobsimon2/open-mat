use crate::Result;
use std::{
    collections::{BTreeMap, HashMap},
    fmt::Write as _,
    fs,
    path::Path,
};

const ACTIONS: &str = include_str!("generated_actions.gd");

pub fn export(input: &Path, scene: &Path, script: &str) -> Result<()> {
    if scene.extension().and_then(|ext| ext.to_str()) != Some("tscn")
        || !res_path(script)
        || !script.ends_with(".gd")
    {
        return Err("expected a .tscn destination and a res://… .gd script path".into());
    }
    let script_file = scene.with_file_name(Path::new(script).file_name().unwrap());
    if scene.exists() || script_file.exists() {
        return Err("destination exists; use a new scene and script".into());
    }
    let (tscn, count) = convert(&fs::read_to_string(input)?, script)?;
    if let Some(parent) = scene.parent() {
        fs::create_dir_all(parent)?;
    }
    fs::write(scene, tscn)?;
    fs::write(script_file, ACTIONS)?;
    println!("{} controls in {}", count, scene.display());
    Ok(())
}

#[derive(Default)]
struct Markup {
    tag: String,
    attrs: BTreeMap<String, String>,
    text: String,
}

fn convert(html: &str, script: &str) -> Result<(String, usize)> {
    let viewport = html
        .lines()
        .find(|line| line.trim_start().starts_with("<main ") && line.contains("data-godot-screen="))
        .ok_or("expected <main data-godot-screen> with width and height in px")?;
    let viewport = parse(viewport)?;
    let mut controls = Vec::new();
    for line in html
        .lines()
        .filter(|line| line.contains("data-node=") && line.trim_start().starts_with('<'))
    {
        let item = parse(line)?;
        let Some(node) = item.attrs.get("data-node") else {
            continue;
        };
        if matches!(
            item.tag.as_str(),
            "div" | "label" | "button" | "input" | "img"
        ) {
            controls.push(item);
        } else {
            return Err(format!("unsupported element <{}> for {node}", item.tag).into());
        }
    }
    if controls.is_empty() {
        return Err("expected at least one control with data-node".into());
    }
    let mut indexes = HashMap::new();
    let mut ext = BTreeMap::new();
    for (index, control) in controls.iter().enumerate() {
        if indexes
            .insert(control.attrs["data-node"].as_str(), index)
            .is_some()
        {
            return Err(format!("duplicate data-node {}", control.attrs["data-node"]).into());
        }
        for (key, kind) in [("data-font", "FontFile"), ("data-texture", "Texture2D")] {
            if let Some(path) = control.attrs.get(key) {
                if !res_path(path) {
                    return Err(format!("invalid resource path {path}").into());
                }
                let id = ext.len() + 2;
                ext.entry(path.as_str()).or_insert((kind, id));
            }
        }
    }
    let css = declarations(
        viewport
            .attrs
            .get("style")
            .ok_or("expected viewport style")?,
    );
    let mut output = format!(
        "[gd_scene format=3]\n\n[ext_resource type=\"Script\" path={} id=\"1\"]\n",
        quoted(script)
    );
    for (path, (kind, id)) in &ext {
        writeln!(
            output,
            "[ext_resource type=\"{kind}\" path={} id=\"{id}\"]",
            quoted(path)
        )?;
    }
    writeln!(output, "\n[node name=\"ImportedUi\" type=\"Control\"]\noffset_right = {}\noffset_bottom = {}\nscript = ExtResource(\"1\")",
        px(&css, "width")?, px(&css, "height")?)?;
    for (index, control) in controls.iter().enumerate() {
        write_control(&mut output, index, control, &indexes, &ext)?;
    }
    Ok((output, controls.len()))
}

fn parse(line: &str) -> Result<Markup> {
    let line = line
        .trim_start()
        .strip_prefix('<')
        .ok_or("expected an HTML tag")?;
    let end = line.find('>').ok_or("missing tag terminator")?;
    let mut opening = &line[..end];
    let split = opening.find(char::is_whitespace).unwrap_or(opening.len());
    let tag = opening[..split].to_owned();
    opening = &opening[split..];
    let mut attrs = BTreeMap::new();
    while !opening.trim_start().is_empty() {
        opening = opening.trim_start();
        let split = opening
            .find(|c: char| c == '=' || c.is_whitespace())
            .unwrap_or(opening.len());
        let key = &opening[..split];
        let rest = opening[split..].trim_start();
        if let Some(value) = rest.strip_prefix("=\"") {
            let end = value.find('"').ok_or("unterminated HTML attribute")?;
            attrs.insert(key.to_owned(), unescape(&value[..end]));
            opening = &value[end + 1..];
        } else if rest.starts_with('=') {
            return Err(format!("expected double quotes on attribute {key}").into());
        } else {
            attrs.insert(key.to_owned(), String::new());
            opening = rest;
        }
    }
    let body = &line[end + 1..];
    let trailing = format!("</{tag}>");
    let text = unescape(body.strip_suffix(&trailing).unwrap_or(body))
        .trim_end_matches('\r')
        .to_owned();
    Ok(Markup { tag, attrs, text })
}

fn write_control(
    out: &mut String,
    index: usize,
    item: &Markup,
    indexes: &HashMap<&str, usize>,
    ext: &BTreeMap<&str, (&str, usize)>,
) -> Result<()> {
    let css = declarations(
        item.attrs
            .get("style")
            .ok_or("expected inline layout style")?,
    );
    let (x, y) = (px(&css, "left")?, px(&css, "top")?);
    let (w, h) = (px(&css, "width")?, px(&css, "height")?);
    let kind = match item.tag.as_str() {
        "button" => "Button",
        "input" => "LineEdit",
        "img" if item.attrs.contains_key("data-texture") => "TextureRect",
        "label" => "Label",
        _ if !item.text.is_empty() => "Label",
        _ => "ColorRect",
    };
    let fill = if item.attrs.contains_key("data-inferred-background") {
        None
    } else {
        css.get("background-color")
            .map(|value| color(value))
            .transpose()?
    };
    if let Some(ref fill) = fill {
        if kind != "ColorRect" {
            writeln!(out, "\n[node name=\"Bg{index}\" type=\"ColorRect\" parent=\".\"]\ncolor = {fill}\nmouse_filter = 2")?;
            offsets(out, x, y, w, h)?;
        }
    }
    writeln!(
        out,
        "\n[node name=\"Ui{index}\" type=\"{kind}\" parent=\".\"]"
    )?;
    offsets(out, x, y, w, h)?;
    if kind == "ColorRect" {
        writeln!(
            out,
            "color = {}\nmouse_filter = 2",
            fill.as_deref().unwrap_or("Color(0, 0, 0, 0)")
        )?;
    }
    if kind == "Button" && fill.is_some() {
        writeln!(out, "flat = true")?;
    }
    write_content(out, kind, item, &css, ext)?;
    if kind == "Button" || kind == "LineEdit" {
        write_interaction(out, kind, item, indexes)?;
    }
    Ok(())
}

fn offsets(out: &mut String, x: f64, y: f64, w: f64, h: f64) -> Result<()> {
    writeln!(
        out,
        "offset_left = {x}\noffset_top = {y}\noffset_right = {}\noffset_bottom = {}",
        x + w,
        y + h
    )?;
    Ok(())
}

fn write_content(
    out: &mut String,
    kind: &str,
    item: &Markup,
    css: &BTreeMap<&str, &str>,
    ext: &BTreeMap<&str, (&str, usize)>,
) -> Result<()> {
    if kind == "TextureRect" {
        let (_, id) = ext[item.attrs["data-texture"].as_str()];
        let stretch = match css.get("object-fit").copied() {
            Some("contain") => 5,
            Some("cover") => 6,
            Some("none") => 4,
            _ => 0,
        };
        writeln!(out, "texture = ExtResource(\"{id}\")\nexpand_mode = 1\nstretch_mode = {stretch}\nmouse_filter = 2")?;
    }
    if !matches!(kind, "Label" | "Button" | "LineEdit") {
        return Ok(());
    }
    let text = if kind == "LineEdit" {
        item.attrs.get("value").map_or("", String::as_str)
    } else {
        &item.text
    };
    writeln!(out, "text = {}", quoted(text))?;
    if let Some(font) = item.attrs.get("data-font") {
        writeln!(
            out,
            "theme_override_fonts/font = ExtResource(\"{}\")",
            ext[font.as_str()].1
        )?;
    }
    if css.contains_key("font-size") {
        writeln!(
            out,
            "theme_override_font_sizes/font_size = {}",
            px(css, "font-size")?.round()
        )?;
    }
    if let Some(value) = css.get("color") {
        writeln!(out, "theme_override_colors/font_color = {}", color(value)?)?;
    }
    let alignment = match css.get("text-align").copied() {
        Some("center") => 1,
        Some("right") => 2,
        Some("justify") => 3,
        _ => 0,
    };
    let property = if kind == "Label" {
        "horizontal_alignment"
    } else {
        "alignment"
    };
    writeln!(out, "{property} = {alignment}")?;
    if kind == "Label" {
        let vertical = match css.get("align-items").copied() {
            Some("center") => 1,
            Some("end") => 2,
            _ => 0,
        };
        writeln!(out, "vertical_alignment = {vertical}\nmouse_filter = 2")?;
        if css.get("white-space").copied() == Some("pre-wrap") {
            writeln!(out, "autowrap_mode = 3")?;
        }
        if css.get("text-overflow").copied() == Some("ellipsis") {
            writeln!(out, "text_overrun_behavior = 3")?;
        }
    }
    Ok(())
}

fn write_interaction(
    out: &mut String,
    kind: &str,
    item: &Markup,
    indexes: &HashMap<&str, usize>,
) -> Result<()> {
    if kind == "Button" && item.attrs.contains_key("disabled") {
        writeln!(out, "disabled = true")?;
    }
    if item.attrs.contains_key("data-focused") {
        writeln!(out, "metadata/ui_focus = true")?;
    }
    let action = item
        .attrs
        .get("data-action")
        .unwrap_or(&item.attrs["data-node"]);
    writeln!(out, "metadata/ui_action = {}", quoted(action))?;
    for (direction, side) in [
        ("left", "left"),
        ("up", "top"),
        ("right", "right"),
        ("down", "bottom"),
    ] {
        if let Some(index) = item
            .attrs
            .get(&format!("data-{direction}"))
            .and_then(|key| indexes.get(key.as_str()))
        {
            writeln!(out, "focus_neighbor_{side} = NodePath(\"../Ui{index}\")")?;
        }
    }
    Ok(())
}

fn declarations(style: &str) -> BTreeMap<&str, &str> {
    style
        .split(';')
        .filter_map(|part| part.split_once(':'))
        .map(|(name, value)| (name.trim(), value.trim()))
        .collect()
}

fn px(css: &BTreeMap<&str, &str>, key: &str) -> Result<f64> {
    let value = css
        .get(key)
        .and_then(|value| value.strip_suffix("px"))
        .ok_or_else(|| format!("expected {key} in px"))?;
    let value: f64 = value.parse()?;
    if !value.is_finite() {
        return Err(format!("nonfinite {key}").into());
    }
    Ok(value)
}

fn color(value: &str) -> Result<String> {
    let hex = value
        .strip_prefix('#')
        .filter(|s| s.is_ascii() && (s.len() == 6 || s.len() == 8))
        .ok_or("expected #RRGGBB or #RRGGBBAA")?;
    let mut rgba = [1.0; 4];
    for (index, channel) in hex.as_bytes().chunks_exact(2).enumerate() {
        rgba[index] = f64::from(u8::from_str_radix(std::str::from_utf8(channel)?, 16)?) / 255.0;
    }
    Ok(format!(
        "Color({:.5}, {:.5}, {:.5}, {:.5})",
        rgba[0], rgba[1], rgba[2], rgba[3]
    ))
}

fn res_path(path: &str) -> bool {
    path.strip_prefix("res://").is_some_and(|tail| {
        !tail.is_empty()
            && !tail.contains('\\')
            && tail.split('/').all(|part| !matches!(part, "" | "." | ".."))
    })
}

fn unescape(value: &str) -> String {
    value
        .replace("&quot;", "\"")
        .replace("&#39;", "'")
        .replace("&#10;", "\n")
        .replace("&gt;", ">")
        .replace("&lt;", "<")
        .replace("&amp;", "&")
}

fn quoted(value: &str) -> String {
    serde_json::to_string(value).unwrap()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn converts_edited_geometry_and_controller_focus() {
        let page = r#"<main data-godot-screen="example" style="width:1920px;height:1080px">
<button data-node="a" data-right="b" data-action="confirm" style="left:35px;top:20px;width:120px;height:48px;color:#abcdefff;">A &amp; B</button>
<button data-node="b" style="left:170px;top:20px;width:100px;height:48px;">Back</button>
<input data-node="name" data-action="rename" value="Atleta" style="left:170px;top:90px;width:100px;height:48px;text-align:right;">
</main>"#;
        let (scene, count) = convert(page, "res://example.gd").unwrap();
        assert_eq!(count, 3);
        assert!(scene.contains("offset_left = 35\n"));
        assert!(scene.contains("text = \"A & B\""));
        assert!(scene.contains("focus_neighbor_right = NodePath(\"../Ui1\")"));
        assert!(scene.contains("metadata/ui_action = \"confirm\""));
        assert!(scene.contains("text = \"Atleta\"\nalignment = 2"));
        assert!(scene.contains("metadata/ui_action = \"rename\""));
    }
}
