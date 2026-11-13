fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();
    let stream = file_content.as_bytes();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    let mut depth = 0;
    let mut in_garbage = false;
    let mut i = 0;
    while i < stream.len() {
        let char = stream[i];
        if in_garbage {
            if char == b'!' {
                i += 1; // skip the canceled character
            } else if char == b'>' {
                in_garbage = false;
            } else {
                part_2_res += 1;
            }
        } else if char == b'<' {
            in_garbage = true;
        } else if char == b'{' {
            depth += 1;
            part_1_res += depth;
        } else if char == b'}' {
            depth -= 1;
        }
        i += 1;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
