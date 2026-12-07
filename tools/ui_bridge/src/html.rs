use crate::{Element, Rect, Result, Snapshot};
use serde::Serialize;
use std::{
    collections::BTreeMap,
    fmt::Write as _,
    fs,
    path::{Path, PathBuf},
};

const STYLE: &str = include_str!("screen.css");
const PREVIEW: &str = include_str!("preview.js");

#[derive(Serialize)]
struct Finding<'a> {
    screen: &'a str,
    locale: &'a str,
    issue: &'static str,
    text: &'a str,
    source: &'a str,
    path: &'a str,
    related: Option<&'a str>,
}

pub fn export(files: &[PathBuf], out: &Path, assets: &Path) -> Result<()> {
    fs::write(out.join("screen.css"), STYLE)?;
    fs::write(out.join("preview.js"), PREVIEW)?;
    let mut snapshots = Vec::new();
    for file in files {
        let snapshot: Snapshot = serde_json::from_str(&fs::read_to_string(file)?)
            .map_err(|error| format!("{}: {error}", file.display()))?;
        if snapshot.schema != 1 || !slug(&snapshot.id) || !slug(&snapshot.locale) {
            return Err(format!("invalid snapshot version or name in {}", file.display()).into());
        }
        snapshots.push((snapshot, file.with_extension("png")));
    }
    let mut findings = Vec::new();
    let mut index = String::from("<!doctype html><meta charset=\"utf-8\"><title>Open Mat UI audit</title><h1>Open Mat UI audit</h1><ul>");
    for (screen, frame) in &snapshots {
        let name = format!("{}__{}.html", screen.locale, screen.id);
        let page = page(screen, assets);
        fs::write(out.join(&name), page)?;
        write!(
            index,
            "<li><a href=\"{name}\">{} · {}</a>",
            screen.locale, screen.id
        )?;
        if frame.is_file() {
            let url = file_url(&fs::canonicalize(frame)?);
            write!(index, " · <a href=\"{}\">Godot frame</a>", escape(&url))?;
        }
        writeln!(index, "</li>")?;
        inspect(screen, &mut findings);
    }
    index.push_str("</ul>");
    fs::write(out.join("index.html"), index)?;
    fs::write(
        out.join("geometry.json"),
        serde_json::to_vec_pretty(&findings)?,
    )?;
    println!(
        "{} HTML screens, {} geometry candidates",
        snapshots.len(),
        findings.len()
    );
    Ok(())
}

fn slug(text: &str) -> bool {
    !text.is_empty()
        && text
            .bytes()
            .all(|c| c.is_ascii_alphanumeric() || c == b'-' || c == b'_')
}

fn page(screen: &Snapshot, assets: &Path) -> String {
    let mut fonts = BTreeMap::new();
    for node in &screen.nodes {
        let next = fonts.len();
        if !node.font.is_empty() {
            fonts.entry(node.font.as_str()).or_insert(next);
        }
    }
    let title = screen.id.replace('-', " ");
    let mut output = format!("<!doctype html>\n<html lang=\"{}\"><meta charset=\"utf-8\"><title>{title}</title>\n<link rel=\"stylesheet\" href=\"screen.css\">\n<style>", screen.locale.replace('_', "-"));
    for (path, index) in &fonts {
        if let Some(url) = asset_url(path, assets) {
            writeln!(
                output,
                "@font-face{{font-family:godot-{index};src:url(\"{url}\")}}"
            )
            .unwrap();
        }
    }
    write!(output, "</style>\n<main aria-label=\"{title}\" data-godot-screen=\"{}\" style=\"width:{}px;height:{}px\">\n", screen.id, screen.viewport[2], screen.viewport[3]).unwrap();
    for (index, node) in screen.nodes.iter().enumerate() {
        let background = native_background(node, &screen.nodes[..index]);
        write_element(&mut output, node, &fonts, assets, background);
    }
    output.push_str("</main>\n<script src=\"preview.js\"></script>\n</html>\n");
    output
}

fn write_element(
    output: &mut String,
    node: &Element,
    fonts: &BTreeMap<&str, usize>,
    assets: &Path,
    background: Option<&str>,
) {
    let tag = if node.kind == "LineEdit" {
        "input"
    } else if node.focus.is_some() {
        "button"
    } else if node.image.is_some() {
        "img"
    } else {
        "div"
    };
    write!(output, "<{tag} class=\"item\"").unwrap();
    attr(output, "data-node", &node.path);
    attr(output, "data-source", &node.source);
    attr(output, "data-kind", &node.kind);
    if node.custom_draw {
        attr(output, "data-godot-draw", "true");
    }
    let plain = node.text.as_deref().unwrap_or("");
    if node.focus.is_some() && plain.is_empty() {
        attr(
            output,
            "aria-label",
            node.path.rsplit('/').next().unwrap_or(&node.path),
        );
    }
    if let Some(focus) = &node.focus {
        write_focus(output, focus);
    }
    if let Some(path) = &node.image {
        attr(output, "data-texture", path);
        if let Some(url) = asset_url(path, assets) {
            attr(output, "src", &url);
        }
        attr(output, "alt", "");
    }
    if !node.font.is_empty() {
        attr(output, "data-font", &node.font);
    }
    let css = style(node, fonts.get(node.font.as_str()).copied(), background);
    if background.is_some() {
        attr(output, "data-inferred-background", "true");
    }
    attr(output, "style", &css);
    if tag == "input" {
        attr(output, "value", plain);
    }
    output.push('>');
    if tag != "input" && tag != "img" {
        write!(output, "{}</{tag}>", escape(plain)).unwrap();
    }
    output.push('\n');
}

fn write_focus(output: &mut String, focus: &crate::Focus) {
    if focus.active {
        attr(output, "data-focused", "true");
    }
    if focus.disabled {
        attr(output, "disabled", "disabled");
    }
    for (side, target) in [
        ("left", &focus.left),
        ("up", &focus.up),
        ("right", &focus.right),
        ("down", &focus.down),
    ] {
        if let Some(path) = target {
            attr(output, &format!("data-{side}"), path);
        }
    }
}

fn style(node: &Element, font: Option<usize>, background: Option<&str>) -> String {
    let [x, y, width, height] = node.rect;
    let mut css = format!("left:{x:.2}px;top:{y:.2}px;width:{width:.2}px;height:{height:.2}px;");
    if let Some(color) = &node.color {
        write!(css, "color:#{color};").unwrap();
    }
    if let Some(fill) = &node.fill {
        write!(css, "background-color:#{fill};").unwrap();
    } else if let Some(fill) = background {
        write!(css, "background-color:#{fill};").unwrap();
    }
    if let Some((width, color)) = &node.border {
        write!(css, "border:{width}px solid #{color};").unwrap();
    }
    if let Some(size) = node.font_size {
        write!(css, "font-size:{size}px;").unwrap();
    }
    if let Some(height) = node.line_height {
        write!(css, "line-height:{height:.2}px;").unwrap();
    }
    if let Some(index) = font {
        write!(css, "font-family:godot-{index};").unwrap();
    }
    if let Some(align) = &node.text_align {
        write!(
            css,
            "text-align:{align};justify-content:{};",
            flex_align(align)
        )
        .unwrap();
    }
    if let Some(align) = &node.vertical_align {
        write!(css, "align-items:{};", flex_align(align)).unwrap();
    }
    if let Some(fit) = &node.object_fit {
        write!(css, "object-fit:{fit};").unwrap();
    }
    if node.wrap {
        css.push_str("white-space:pre-wrap;");
    }
    if node.trim {
        css.push_str("overflow:hidden;text-overflow:ellipsis;");
    }
    if !inside(node.rect, node.clip, 1.0) {
        let [cx, cy, cw, ch] = node.clip;
        let inset = [cy - y, x + width - cx - cw, y + height - cy - ch, cx - x];
        write!(
            css,
            "clip-path:inset({:.2}px {:.2}px {:.2}px {:.2}px);",
            inset[0].max(0.0),
            inset[1].max(0.0),
            inset[2].max(0.0),
            inset[3].max(0.0)
        )
        .unwrap();
    }
    css
}

fn flex_align(align: &str) -> &str {
    match align {
        "center" => "center",
        "right" | "bottom" => "end",
        _ => "start",
    }
}

pub fn escape(value: &str) -> String {
    value
        .replace('&', "&amp;")
        .replace('<', "&lt;")
        .replace('>', "&gt;")
        .replace('"', "&quot;")
        .replace('\'', "&#39;")
        .replace('\n', "&#10;")
}

fn attr(output: &mut String, key: &str, value: &str) {
    write!(output, " {key}=\"{}\"", escape(value)).unwrap();
}

fn asset_url(path: &str, root: &Path) -> Option<String> {
    let file = root.join(path.strip_prefix("res://")?);
    if !file.is_file() {
        return None;
    }
    Some(file_url(&file))
}

fn file_url(file: &Path) -> String {
    let mut url = String::from("file://");
    for byte in file.to_string_lossy().bytes() {
        match byte {
            b'A'..=b'Z' | b'a'..=b'z' | b'0'..=b'9' | b'/' | b'-' | b'_' | b'.' | b'~' => {
                url.push(byte as char)
            }
            _ => write!(url, "%{byte:02X}").unwrap(),
        }
    }
    url
}

fn native_background<'a>(node: &Element, drawn: &'a [Element]) -> Option<&'a str> {
    // Only copy an opaque solid background with a known extents. Images and
    // custom paint take precedence because their actual pixels were not sampled.
    if node.text.is_none() || node.fill.is_some() {
        return None;
    }
    let visible = intersection(node.rect, node.clip);
    for candidate in drawn.iter().rev() {
        let bounds = intersection(candidate.rect, candidate.clip);
        let shared = intersection(visible, bounds);
        if shared[2] <= 0.0 || shared[3] <= 0.0 {
            continue;
        }
        if candidate.image.is_some() {
            return None;
        }
        if let Some(fill) = &candidate.fill {
            if !inside(visible, bounds, 0.0) || !fill.ends_with("ff") {
                return None;
            }
            return Some(fill);
        }
        if candidate.custom_draw {
            return None;
        }
    }
    None
}

fn inspect<'a>(screen: &'a Snapshot, findings: &mut Vec<Finding<'a>>) {
    let mut visible_text: Vec<(usize, &Element, Rect)> = Vec::new();
    for (paint, node) in screen.nodes.iter().enumerate() {
        let Some(text) = node.text.as_deref() else {
            continue;
        };
        let Some([width, height]) = node.text_size else {
            continue;
        };
        let overlap = intersection(node.rect, node.clip);
        if overlap[2] < 1.0 || overlap[3] < 1.0 {
            continue;
        }
        if width > node.rect[2] + 10.0 && !node.wrap && node.kind != "LineEdit" {
            let issue = if node.trim {
                "one-line text truncated"
            } else {
                "one-line text wider than control"
            };
            findings.push(finding(screen, node, text, issue, None));
        }
        let width = width.min(node.rect[2]);
        let height = height.min(node.rect[3]);
        let dx = alignment(node.text_align.as_deref(), node.rect[2] - width);
        let dy = alignment(node.vertical_align.as_deref(), node.rect[3] - height);
        let text_box = [node.rect[0] + dx, node.rect[1] + dy, width, height];
        if !inside(text_box, screen.viewport, 6.0) {
            findings.push(finding(screen, node, text, "text outside viewport", None));
        }
        visible_text.push((paint, node, intersection(text_box, node.clip)));
    }
    for (index, (first_paint, first, a)) in visible_text.iter().enumerate() {
        for (_, second, b) in &visible_text[index + 1..] {
            if first.layer != second.layer {
                continue;
            }
            let shared = intersection(*a, *b);
            if shared[2] > 12.0
                && shared[3] > 10.0
                && shared[2] * shared[3] > (a[2] * a[3]).min(b[2] * b[3]) * 0.12
                && !screen.nodes[first_paint + 1..]
                    .iter()
                    .any(|cover| covers_text(cover, shared))
            {
                findings.push(finding(
                    screen,
                    first,
                    first.text.as_deref().unwrap(),
                    "text overlap candidate",
                    second.text.as_deref(),
                ));
            }
        }
    }
}

fn covers_text(node: &Element, text: Rect) -> bool {
    // Modal panels can be slightly translucent while fully obscuring text.
    let alpha = node
        .fill
        .as_deref()
        .and_then(|color| color.get(6..8))
        .and_then(|alpha| u8::from_str_radix(alpha, 16).ok());
    matches!(node.kind.as_str(), "Panel" | "PanelContainer")
        && alpha.is_some_and(|alpha| alpha >= 247)
        && inside(text, intersection(node.rect, node.clip), 0.0)
}

fn finding<'a>(
    screen: &'a Snapshot,
    node: &'a Element,
    text: &'a str,
    issue: &'static str,
    related: Option<&'a str>,
) -> Finding<'a> {
    Finding {
        screen: &screen.id,
        locale: &screen.locale,
        issue,
        text,
        source: &node.source,
        path: &node.path,
        related,
    }
}

fn alignment(value: Option<&str>, space: f64) -> f64 {
    match value {
        Some("right" | "bottom") => space,
        Some("center") => space / 2.0,
        _ => 0.0,
    }
}

fn intersection(a: Rect, b: Rect) -> Rect {
    let x = a[0].max(b[0]);
    let y = a[1].max(b[1]);
    [
        x,
        y,
        ((a[0] + a[2]).min(b[0] + b[2]) - x).max(0.0),
        ((a[1] + a[3]).min(b[1] + b[3]) - y).max(0.0),
    ]
}

fn inside(a: Rect, b: Rect, margin: f64) -> bool {
    a[0] >= b[0] - margin
        && a[1] >= b[1] - margin
        && a[0] + a[2] <= b[0] + b[2] + margin
        && a[1] + a[3] <= b[1] + b[3] + margin
}
