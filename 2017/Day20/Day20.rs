use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

#[derive(Clone)]
struct Particle {
    position: [i64; 3],
    velocity: [i64; 3],
    acceleration: [i64; 3],
}

fn manhattan(vector: &[i64; 3]) -> i64 {
    vector.iter().map(|value| value.abs()).sum()
}

// After t ticks a position is p + v * t + a * t * (t + 1) / 2, so jump far ahead
// and compare distances. Comparing |a| alone is not enough: particles can tie.
fn distance_after(particle: &Particle, ticks: i64) -> i64 {
    let mut position = [0; 3];
    for i in 0..3 {
        position[i] = particle.position[i]
            + particle.velocity[i] * ticks
            + particle.acceleration[i] * ticks * (ticks + 1) / 2;
    }
    manhattan(&position)
}

fn numbers(line: &str) -> Vec<i64> {
    line.split(|c: char| !c.is_ascii_digit() && c != '-')
        .filter(|part| !part.is_empty())
        .map(|part| part.parse().unwrap())
        .collect()
}

fn main() {
    let file_content = read_text();

    let mut particles = vec![];
    for line in file_content.lines() {
        // e.g. "p=< 3,0,0>, v=< 2,0,0>, a=<-1,0,0>"
        let v = numbers(line);
        particles.push(Particle {
            position: [v[0], v[1], v[2]],
            velocity: [v[3], v[4], v[5]],
            acceleration: [v[6], v[7], v[8]],
        });
    }

    let mut part_1_res = 0;
    for i in 1..particles.len() {
        if distance_after(&particles[i], 1_000_000) < distance_after(&particles[part_1_res], 1_000_000) {
            part_1_res = i;
        }
    }

    // Part 2: tick until collisions are long over
    let mut alive = particles.clone();
    for _ in 0..1000 {
        let mut places: HashMap<[i64; 3], i32> = HashMap::new();
        for particle in alive.iter_mut() {
            for i in 0..3 {
                particle.velocity[i] += particle.acceleration[i];
                particle.position[i] += particle.velocity[i];
            }
            *places.entry(particle.position).or_insert(0) += 1;
        }
        alive.retain(|particle| places[&particle.position] == 1);
    }
    let part_2_res = alive.len();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
