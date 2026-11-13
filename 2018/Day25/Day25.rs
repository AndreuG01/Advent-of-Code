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

fn distance(a: &[i64], b: &[i64]) -> i64 {
    a.iter().zip(b).map(|(x, y)| (x - y).abs()).sum()
}

fn main() {
    let file_content = read_text();
    let points: Vec<Vec<i64>> = file_content.lines().map(numbers_in).collect();

    // Flood fill: every point reached from a new one is in its constellation
    let mut part_1_res = 0;
    let mut visited = vec![false; points.len()];
    for start in 0..points.len() {
        if visited[start] {
            continue;
        }
        part_1_res += 1;
        visited[start] = true;
        let mut pending = vec![start];
        while let Some(curr) = pending.pop() {
            for other in 0..points.len() {
                if !visited[other] && distance(&points[curr], &points[other]) <= 3 {
                    visited[other] = true;
                    pending.push(other);
                }
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: 0");
}
