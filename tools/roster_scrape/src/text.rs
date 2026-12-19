//! Small text helpers for the regular HTML of the three sources.

/// The text between `open` and `close` after `from`, and where it ends.
/// Example: between("<b>x</b>", 0, "<b>", "</b>") -> Some(("x", 8))
pub fn between<'a>(page: &'a str, from: usize, open: &str, close: &str) -> Option<(&'a str, usize)> {
    let start = page.get(from..)?.find(open)? + from + open.len();
    let end = page[start..].find(close)? + start;
    Some((&page[start..end], end + close.len()))
}

/// Tags out, common entities decoded, spaces collapsed.
pub fn plain(html: &str) -> String {
    let mut out = String::new();
    let mut in_tag = false;
    for letter in html.chars() {
        match letter {
            '<' => in_tag = true,
            '>' => in_tag = false,
            _ if !in_tag => out.push(letter),
            _ => {}
        }
    }
    let decoded = out.replace("&amp;", "&").replace("&#8217;", "'").replace("&#039;", "'").replace("&nbsp;", " ");
    decoded.split_whitespace().collect::<Vec<_>>().join(" ")
}

/// Lower case without accents, to compare names across sources.
/// Example: fold("João Inácio") -> "joao inacio"
pub fn fold(name: &str) -> String {
    name.to_lowercase()
        .chars()
        .map(|letter| match letter {
            'á' | 'à' | 'â' | 'ã' | 'ä' => 'a',
            'é' | 'è' | 'ê' | 'ë' => 'e',
            'í' | 'ì' | 'î' | 'ï' => 'i',
            'ó' | 'ò' | 'ô' | 'õ' | 'ö' => 'o',
            'ú' | 'ù' | 'û' | 'ü' => 'u',
            'ç' => 'c',
            'ñ' => 'n',
            other => other,
        })
        .filter(|letter| letter.is_ascii_alphanumeric() || *letter == ' ')
        .collect()
}

/// A stable number from a text (FNV-1a), so the roster is the same on every run.
pub fn stable(text: &str) -> u64 {
    let sum = text.bytes().fold(0xcbf29ce484222325u64, |sum, byte| (sum ^ byte as u64).wrapping_mul(0x100000001b3));
    // The low bits of FNV follow the last letter: fold the high ones in before a modulo.
    sum ^ (sum >> 29) ^ (sum >> 47)
}

/// A JSON string literal.
pub fn quoted(text: &str) -> String {
    let mut out = String::from("\"");
    for letter in text.chars() {
        match letter {
            '"' => out.push_str("\\\""),
            '\\' => out.push_str("\\\\"),
            control if (control as u32) < 0x20 => out.push(' '),
            other => out.push(other),
        }
    }
    out + "\""
}
