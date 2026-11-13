use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Moves tail one step towards head, if they are no longer touching
fn follow(head: (i32, i32), tail: &mut (i32, i32)) {
    let dx = head.0 - tail.0;
    let dy = head.1 - tail.1;
    if dx.abs() > 1 || dy.abs() > 1 {
        tail.0 += dx.signum();
        tail.1 += dy.signum();
    }
}

fn simulate(moves: &[(char, i32)], num_knots: usize) -> usize {
    let mut positions = vec![(0, 0); num_knots];
    let mut tail_pos = HashSet::from([(0, 0)]);

    for (direction, steps) in moves {
        for _ in 0..*steps {
            match direction {
                'U' => positions[0].1 += 1,
                'D' => positions[0].1 -= 1,
                'R' => positions[0].0 += 1,
                _ => positions[0].0 -= 1,
            }
            for j in 1..num_knots {
                let head = positions[j - 1];
                follow(head, &mut positions[j]);
            }
            tail_pos.insert(positions[num_knots - 1]);
        }
    }
    tail_pos.len()
}

fn main() {
    let file_content = read_text();

    let moves: Vec<(char, i32)> = file_content
        .lines()
        .map(|line| {
            let (direction, steps) = line.split_once(' ').unwrap();
            (direction.chars().next().unwrap(), steps.parse().unwrap())
        })
        .collect();

    let part_1_res = simulate(&moves, 2);
    let part_2_res = simulate(&moves, 10);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
