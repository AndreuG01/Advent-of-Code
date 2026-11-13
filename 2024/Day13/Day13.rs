fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Number of presses of each button, or (0, 0) if the prize can't be reached with whole presses
fn solve(a1: i64, b1: i64, a2: i64, b2: i64, a: i64, b: i64) -> (i64, i64) {
    let top = b1 * b - b2 * a;
    let bottom = b1 * a2 - b2 * a1;
    if top % bottom != 0 {
        return (0, 0);
    }
    let x = top / bottom;
    if (a - a1 * x) % b1 != 0 {
        return (0, 0);
    }
    (x, (a - a1 * x) / b1)
}

// The two numbers of "Button A: X+94, Y+34" or "Prize: X=8400, Y=5400"
fn read_values(line: &str) -> (i64, i64) {
    let numbers: Vec<i64> = line
        .split(|char: char| !char.is_ascii_digit())
        .filter(|part| !part.is_empty())
        .map(|part| part.parse().unwrap())
        .collect();
    (numbers[0], numbers[1])
}

fn main() {
    let file_content = read_text();
    let lines: Vec<&str> = file_content.lines().collect();

    let mut part_1_res = 0;
    let mut part_2_res = 0;
    for machine in lines.chunks(4) {
        let (a1, a2) = read_values(machine[0]);
        let (b1, b2) = read_values(machine[1]);
        let (a, b) = read_values(machine[2]);

        let (x, y) = solve(a1, b1, a2, b2, a, b);
        part_1_res += x * 3 + y;
        let (new_x, new_y) = solve(a1, b1, a2, b2, a + 10000000000000, b + 10000000000000);
        part_2_res += new_x * 3 + new_y;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
