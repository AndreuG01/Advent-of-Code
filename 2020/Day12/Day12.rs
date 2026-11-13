use std::env;
use std::fs;

fn movement(action: char) -> Option<(i32, i32)> {
    match action {
        'N' => Some((0, 1)),
        'S' => Some((0, -1)),
        'E' => Some((1, 0)),
        'W' => Some((-1, 0)),
        _ => None,
    }
}

fn turn_right(mut x: i32, mut y: i32, degrees: i32) -> (i32, i32) {
    for _ in 0..degrees / 90 {
        (x, y) = (y, -x);
    }
    (x, y)
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let instructions: Vec<(char, i32)> = file_content
        .lines()
        .map(|line| (line.chars().next().unwrap(), line[1..].parse().unwrap()))
        .collect();

    // Part 1: (d_x, d_y) is the direction the ship is facing
    let (mut x, mut y) = (0, 0);
    let (mut d_x, mut d_y) = (1, 0);
    for &(action, value) in &instructions {
        if let Some((m_x, m_y)) = movement(action) {
            x += m_x * value;
            y += m_y * value;
        } else if action == 'F' {
            x += d_x * value;
            y += d_y * value;
        } else {
            (d_x, d_y) = turn_right(d_x, d_y, if action == 'R' { value } else { 360 - value });
        }
    }
    let part_1_res = x.abs() + y.abs();

    // Part 2: the same, but N, S, E and W move the waypoint (w_x, w_y)
    (x, y) = (0, 0);
    let (mut w_x, mut w_y) = (10, 1);
    for &(action, value) in &instructions {
        if let Some((m_x, m_y)) = movement(action) {
            w_x += m_x * value;
            w_y += m_y * value;
        } else if action == 'F' {
            x += w_x * value;
            y += w_y * value;
        } else {
            (w_x, w_y) = turn_right(w_x, w_y, if action == 'R' { value } else { 360 - value });
        }
    }
    let part_2_res = x.abs() + y.abs();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
