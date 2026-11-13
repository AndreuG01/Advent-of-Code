use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Every integer in the text, with its sign
fn find_numbers(text: &str) -> Vec<i64> {
    let chars: Vec<char> = text.chars().collect();
    let mut numbers = vec![];
    let mut i = 0;
    while i < chars.len() {
        let negative = chars[i] == '-' && i + 1 < chars.len() && chars[i + 1].is_ascii_digit();
        if negative || chars[i].is_ascii_digit() {
            let start = i;
            i += 1;
            while i < chars.len() && chars[i].is_ascii_digit() {
                i += 1;
            }
            numbers.push(chars[start..i].iter().collect::<String>().parse().unwrap());
        } else {
            i += 1;
        }
    }
    numbers
}

fn count_overlaps(file_content: &str, diagonals: bool) -> usize {
    let mut all_points_counter = HashMap::new();
    for line in file_content.lines() {
        let numbers = find_numbers(line);
        let (x1, y1, x2, y2) = (numbers[0], numbers[1], numbers[2], numbers[3]);

        if x1 != x2 && y1 != y2 && !diagonals {
            continue;
        }

        // Each step moves x and y by -1, 0 or 1
        let step_x = (x2 - x1).signum();
        let step_y = (y2 - y1).signum();
        for i in 0..=(x2 - x1).abs().max((y2 - y1).abs()) {
            *all_points_counter.entry((x1 + i * step_x, y1 + i * step_y)).or_insert(0) += 1;
        }
    }
    all_points_counter.values().filter(|count| **count > 1).count()
}

fn main() {
    let file_content = read_text();

    let part_1_res = count_overlaps(&file_content, false);
    let part_2_res = count_overlaps(&file_content, true);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
