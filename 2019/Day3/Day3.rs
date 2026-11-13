use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn wire_points(path: &str) -> HashMap<(i32, i32), i32> {
    // points[(x, y)] = the steps needed to reach that point for the first time
    let mut points = HashMap::new();
    let (mut x, mut y, mut steps) = (0, 0, 0);
    for movement in path.split(',') {
        let (dx, dy) = match &movement[..1] {
            "R" => (1, 0),
            "L" => (-1, 0),
            "U" => (0, 1),
            _ => (0, -1),
        };
        let length: i32 = movement[1..].parse().unwrap();
        for _ in 0..length {
            x += dx;
            y += dy;
            steps += 1;
            points.entry((x, y)).or_insert(steps);
        }
    }
    points
}

fn main() {
    let file_content = read_text();
    let lines: Vec<&str> = file_content.lines().collect();
    let first = wire_points(lines[0]);
    let second = wire_points(lines[1]);

    let mut part_1_res = i32::MAX;
    let mut part_2_res = i32::MAX;
    for (point, steps) in &first {
        if let Some(other) = second.get(point) {
            part_1_res = part_1_res.min(point.0.abs() + point.1.abs());
            part_2_res = part_2_res.min(steps + other);
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
