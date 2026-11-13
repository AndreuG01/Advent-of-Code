fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();
    let (patterns_section, designs_section) = file_content.split_once("\n\n").unwrap();

    let patterns: Vec<&[u8]> = patterns_section.split(',').map(|pattern| pattern.trim().as_bytes()).collect();

    let mut part_1_res = 0;
    let mut part_2_res: u64 = 0;
    for design in designs_section.lines().map(|line| line.as_bytes()) {
        // ways[i] counts the arrangements of the design from position i on. Every
        // arrangement starts with some towel that matches the beginning, followed
        // by any arrangement of what is left.
        let mut ways = vec![0; design.len() + 1];
        ways[design.len()] = 1;
        for i in (0..design.len()).rev() {
            for pattern in &patterns {
                if design[i..].starts_with(pattern) {
                    ways[i] += ways[i + pattern.len()];
                }
            }
        }
        if ways[0] > 0 {
            part_1_res += 1;
        }
        part_2_res += ways[0];
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
