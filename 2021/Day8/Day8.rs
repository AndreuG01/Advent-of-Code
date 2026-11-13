use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn matches(string: &str, other: &str) -> usize {
    other.chars().filter(|c| string.contains(*c)).count()
}

// The first signal that passes the check, removed from the list
fn take_signal<'a>(signals: &mut Vec<&'a str>, other: &str, check: fn(usize) -> bool) -> &'a str {
    let position = signals.iter().position(|signal| check(matches(signal, other))).unwrap();
    signals.remove(position)
}

fn sort_string(string: &str) -> String {
    let mut chars: Vec<char> = string.chars().collect();
    chars.sort();
    chars.into_iter().collect()
}

fn main() {
    let file_content = read_text();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for line in file_content.lines() {
        let (input_part, output_part) = line.split_once(" | ").unwrap();
        let output: Vec<&str> = output_part.split(' ').collect();

        part_1_res += output.iter().filter(|digit| [2, 3, 4, 7].contains(&digit.len())).count();

        let mut numbers = [""; 10];
        let mut five_length_list = vec![];
        let mut six_length_list = vec![];
        for signal in input_part.split(' ') {
            match signal.len() {
                2 => numbers[1] = signal,
                4 => numbers[4] = signal,
                3 => numbers[7] = signal,
                7 => numbers[8] = signal,
                5 => five_length_list.push(signal),
                _ => six_length_list.push(signal),
            }
        }

        // Given a 1 and 2, 3, 5, only the 3 has both segments of the 1
        numbers[3] = take_signal(&mut five_length_list, numbers[1], |total| total == 2);
        // Given a 4 and 2, 5, the 5 has 3 of its segments
        numbers[5] = take_signal(&mut five_length_list, numbers[4], |total| total == 3);
        // The remaining number is the 2
        numbers[2] = five_length_list[0];
        // Given a 7 and 0, 6, 9, only the 6 doesn't have its 3 segments
        numbers[6] = take_signal(&mut six_length_list, numbers[7], |total| total != 3);
        // Given a 4 and 0, 9, the 9 has its 4 segments
        numbers[9] = take_signal(&mut six_length_list, numbers[4], |total| total == 4);
        // The remaining number is the 0
        numbers[0] = six_length_list[0];

        let sorted_numbers: HashMap<String, i32> = numbers.iter().enumerate().map(|(i, signal)| (sort_string(signal), i as i32)).collect();
        part_2_res += output.iter().fold(0, |value, digit| value * 10 + sorted_numbers[&sort_string(digit)]);
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
