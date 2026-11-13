use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Every integer in a line, with its sign when it has one
fn numbers_in(line: &str) -> Vec<i64> {
    let chars: Vec<char> = line.chars().collect();
    let mut numbers = vec![];
    let mut i = 0;
    while i < chars.len() {
        let negative = chars[i] == '-' && i + 1 < chars.len() && chars[i + 1].is_ascii_digit();
        if chars[i].is_ascii_digit() || negative {
            let mut end = i + negative as usize;
            let mut value = 0i64;
            while end < chars.len() && chars[end].is_ascii_digit() {
                value = value * 10 + chars[end].to_digit(10).unwrap() as i64;
                end += 1;
            }
            numbers.push(if negative { -value } else { value });
            i = end;
        } else {
            i += 1;
        }
    }
    numbers
}

fn main() {
    let file_content = read_text();
    // e.g. "#123 @ 3,2: 5x4" -> (123, 3, 2, 5, 4)
    let claims: Vec<Vec<i64>> = file_content.lines().map(numbers_in).collect();

    let mut fabric: HashMap<(i64, i64), i32> = HashMap::new();
    for claim in &claims {
        for x in claim[1]..claim[1] + claim[3] {
            for y in claim[2]..claim[2] + claim[4] {
                *fabric.entry((x, y)).or_insert(0) += 1;
            }
        }
    }

    let part_1_res = fabric.values().filter(|&&count| count >= 2).count();

    let mut part_2_res = 0;
    for claim in &claims {
        let intact = (claim[1]..claim[1] + claim[3])
            .all(|x| (claim[2]..claim[2] + claim[4]).all(|y| fabric[&(x, y)] == 1));
        if intact {
            part_2_res = claim[0];
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
