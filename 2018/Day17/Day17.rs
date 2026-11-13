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

// '#' clay, '|' water passing through, '~' water at rest
type Ground = HashMap<(i64, i64), char>;

fn at(ground: &Ground, x: i64, y: i64) -> char {
    *ground.get(&(x, y)).unwrap_or(&' ')
}

fn solid(ground: &Ground, x: i64, y: i64) -> bool {
    matches!(at(ground, x, y), '#' | '~')
}

// Walk sideways on top of something solid.
// Returns the last x reached and whether a wall stopped the water
fn spread(ground: &Ground, mut x: i64, y: i64, step: i64) -> (i64, bool) {
    loop {
        if at(ground, x + step, y) == '#' {
            return (x, true);
        }
        x += step;
        if !solid(ground, x, y + 1) {
            return (x, false);
        }
    }
}

fn main() {
    let file_content = read_text();

    let mut ground: Ground = HashMap::new();
    for line in file_content.lines() {
        let numbers = numbers_in(line);
        for other in numbers[1]..=numbers[2] {
            if line.starts_with('x') {
                ground.insert((numbers[0], other), '#');
            } else {
                ground.insert((other, numbers[0]), '#');
            }
        }
    }

    let min_y = ground.keys().map(|pos| pos.1).min().unwrap();
    let max_y = ground.keys().map(|pos| pos.1).max().unwrap();

    let mut sources = vec![(500, 0)];
    while let Some((x, mut y)) = sources.pop() {
        // Fall until landing on something, or leaving the map
        while y < max_y && !solid(&ground, x, y + 1) && at(&ground, x, y + 1) != '|' {
            y += 1;
            ground.insert((x, y), '|');
        }
        if y >= max_y || at(&ground, x, y + 1) == '|' {
            continue;
        }

        // Fill row by row until the water finds a way out
        loop {
            let (left, left_wall) = spread(&ground, x, y, -1);
            let (right, right_wall) = spread(&ground, x, y, 1);
            let fill = if left_wall && right_wall { '~' } else { '|' };
            for column in left..=right {
                ground.insert((column, y), fill);
            }
            if fill == '|' {
                if !left_wall {
                    sources.push((left, y));
                }
                if !right_wall {
                    sources.push((right, y));
                }
                break;
            }
            y -= 1;
        }
    }

    let mut part_1_res = 0;
    let mut part_2_res = 0;
    for (pos, cell) in &ground {
        if min_y <= pos.1 && pos.1 <= max_y {
            part_1_res += matches!(cell, '|' | '~') as i32;
            part_2_res += (*cell == '~') as i32;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
