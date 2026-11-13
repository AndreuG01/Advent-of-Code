fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn decompressed_length(text: &[u8], recursive: bool) -> u64 {
    // Only the length is needed: the decompressed text itself would be too big
    let mut length = 0;
    let mut i = 0;
    while i < text.len() {
        if text[i] == b'(' {
            let end = i + text[i..].iter().position(|&c| c == b')').unwrap();
            let marker = std::str::from_utf8(&text[i + 1..end]).unwrap();
            let (count, times) = marker.split_once('x').unwrap();
            let (count, times): (usize, u64) = (count.parse().unwrap(), times.parse().unwrap());
            let data = &text[end + 1..end + 1 + count];
            length += times * if recursive { decompressed_length(data, true) } else { count as u64 };
            i = end + 1 + count;
        } else {
            length += 1;
            i += 1;
        }
    }
    length
}

fn main() {
    let file_content = read_text();

    // Whitespace is ignored
    let text: Vec<u8> = file_content.bytes().filter(|c| !c.is_ascii_whitespace()).collect();

    println!("Part 1 res: {}", decompressed_length(&text, false));
    println!("Part 2 res: {}", decompressed_length(&text, true));
}
