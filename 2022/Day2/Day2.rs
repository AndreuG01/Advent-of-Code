fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    // PART 1: X, Y, Z are rock, paper, scissors. PART 2: X -> lose, Y -> draw, Z -> win
    for line in file_content.lines() {
        let (score_1, score_2) = match line {
            "A X" => (4, 3),
            "A Y" => (8, 4),
            "A Z" => (3, 8),
            "B X" => (1, 1),
            "B Y" => (5, 5),
            "B Z" => (9, 9),
            "C X" => (7, 2),
            "C Y" => (2, 6),
            _ => (6, 7),
        };
        part_1_res += score_1;
        part_2_res += score_2;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
