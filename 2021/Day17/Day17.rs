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

// Returns the highest y reached, or -1 if the probe never stops inside the target
fn launch(mut velocity_x: i64, mut velocity_y: i64, target: &[i64]) -> i64 {
    let (mut x, mut y, mut highest) = (0, 0, 0);
    while x <= target[1] && y >= target[2] {
        x += velocity_x;
        y += velocity_y;
        highest = highest.max(y);
        if x >= target[0] && x <= target[1] && y >= target[2] && y <= target[3] {
            return highest;
        }
        velocity_x = (velocity_x - 1).max(0);
        velocity_y -= 1;
    }
    -1
}

fn main() {
    // "target area: x=20..30, y=-10..-5"
    let target = find_numbers(&read_text());

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for velocity_x in 1..=target[1] {
        // Going up, the probe comes back to y = 0 with the same speed, so a bigger velocity_y overshoots
        for velocity_y in target[2]..=-target[2] {
            let highest = launch(velocity_x, velocity_y, &target);
            if highest != -1 {
                part_1_res = part_1_res.max(highest);
                part_2_res += 1;
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
