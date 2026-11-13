fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn gcd(a: i64, b: i64) -> i64 {
    if b == 0 { a } else { gcd(b, a % b) }
}

fn step_axis(position: &mut [i64], velocity: &mut [i64]) {
    for i in 0..position.len() {
        for j in 0..position.len() {
            if position[i] < position[j] {
                velocity[i] += 1;
            } else if position[i] > position[j] {
                velocity[i] -= 1;
            }
        }
    }
    for i in 0..position.len() {
        position[i] += velocity[i];
    }
}

fn axis_period(positions: &[Vec<i64>], axis: usize) -> i64 {
    // Every step can be undone, so the first repeated state is the initial one
    let mut position: Vec<i64> = positions.iter().map(|moon| moon[axis]).collect();
    let mut velocity = vec![0; position.len()];
    let start = position.clone();
    let mut steps = 0;
    loop {
        step_axis(&mut position, &mut velocity);
        steps += 1;
        if position == start && velocity.iter().all(|&value| value == 0) {
            return steps;
        }
    }
}

fn numbers(line: &str) -> Vec<i64> {
    line.split(|c: char| !c.is_ascii_digit() && c != '-').filter(|part| !part.is_empty()).map(|part| part.parse().unwrap()).collect()
}

fn main() {
    let positions: Vec<Vec<i64>> = read_text().lines().map(numbers).collect();

    // The axes don't depend on each other
    let mut moved = positions.clone();
    let mut velocities = vec![vec![0; 3]; positions.len()];
    for axis in 0..3 {
        let mut position: Vec<i64> = moved.iter().map(|moon| moon[axis]).collect();
        let mut velocity = vec![0; position.len()];
        for _ in 0..1000 {
            step_axis(&mut position, &mut velocity);
        }
        for i in 0..moved.len() {
            moved[i][axis] = position[i];
            velocities[i][axis] = velocity[i];
        }
    }
    let mut part_1_res = 0;
    for i in 0..moved.len() {
        let potential: i64 = moved[i].iter().map(|value| value.abs()).sum();
        let kinetic: i64 = velocities[i].iter().map(|value| value.abs()).sum();
        part_1_res += potential * kinetic;
    }

    let mut part_2_res = 1;
    for axis in 0..3 {
        let period = axis_period(&positions, axis);
        part_2_res = part_2_res / gcd(part_2_res, period) * period;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
