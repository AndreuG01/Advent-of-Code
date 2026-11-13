fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn closing_character(character: char) -> char {
    match character {
        '[' => ']',
        '(' => ')',
        '<' => '>',
        _ => '}',
    }
}

fn corrupted_score(character: char) -> i32 {
    match character {
        ')' => 3,
        ']' => 57,
        '}' => 1197,
        _ => 25137,
    }
}

fn closing_score(character: char) -> u64 {
    match character {
        ')' => 1,
        ']' => 2,
        '}' => 3,
        _ => 4,
    }
}

fn main() {
    let file_content = read_text();

    let mut part_1_res = 0;
    let mut score_list = vec![];

    for line in file_content.lines() {
        let mut stack = vec![];
        let mut corrupted = false;
        for c in line.chars() {
            if "[(<{".contains(c) {
                // If the character is not a closing character, push it to the stack
                stack.push(c);
            } else if closing_character(stack.pop().unwrap()) != c {
                // The top character does not close the chunk
                part_1_res += corrupted_score(c);
                corrupted = true;
                break;
            }
        }

        if !corrupted {
            let total_score = stack.iter().rev().fold(0, |score, c| score * 5 + closing_score(closing_character(*c)));
            score_list.push(total_score);
        }
    }

    score_list.sort();
    let part_2_res = score_list[score_list.len() / 2];

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
