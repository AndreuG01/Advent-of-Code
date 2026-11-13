use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn find_marker(s: &[u8], size: usize) -> usize {
    for i in 0..s.len() - size {
        let marker: HashSet<&u8> = s[i..i + size].iter().collect();
        if marker.len() == size {
            return i + size;
        }
    }
    0
}

fn main() {
    let file_content = read_text();

    // The example has several signals, one per line
    for line in file_content.lines() {
        println!("Part 1 res: {}", find_marker(line.as_bytes(), 4));
        println!("Part 2 res: {}", find_marker(line.as_bytes(), 14));
    }
}
