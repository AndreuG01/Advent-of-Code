use std::collections::HashSet;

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
    let coordinates: Vec<Vec<i64>> = file_content.lines().map(numbers_in).collect();

    // The example uses a smaller limit than the real input
    let max_total = if input_path().contains("example") { 32 } else { 10000 };

    let min_x = coordinates.iter().map(|c| c[0]).min().unwrap();
    let max_x = coordinates.iter().map(|c| c[0]).max().unwrap();
    let min_y = coordinates.iter().map(|c| c[1]).min().unwrap();
    let max_y = coordinates.iter().map(|c| c[1]).max().unwrap();

    let mut part_2_res = 0;
    let mut areas = vec![0; coordinates.len()];
    let mut infinite = HashSet::new();
    for x in min_x..=max_x {
        for y in min_y..=max_y {
            let distances: Vec<i64> = coordinates.iter().map(|c| (x - c[0]).abs() + (y - c[1]).abs()).collect();
            let closest = *distances.iter().min().unwrap();

            if distances.iter().sum::<i64>() < max_total {
                part_2_res += 1;
            }

            if distances.iter().filter(|&&d| d == closest).count() == 1 {
                let owner = distances.iter().position(|&d| d == closest).unwrap();
                areas[owner] += 1;
                // An area that reaches the border keeps growing outside of it
                if x == min_x || x == max_x || y == min_y || y == max_y {
                    infinite.insert(owner);
                }
            }
        }
    }

    let part_1_res = (0..areas.len()).filter(|i| !infinite.contains(i)).map(|i| areas[i]).max().unwrap();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
