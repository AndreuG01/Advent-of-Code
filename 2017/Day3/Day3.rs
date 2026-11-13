use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let target: i32 = read_text().parse().unwrap();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    // Square n is the last one of ring r when n = (2r + 1)^2
    let mut ring = 0;
    while (2 * ring + 1) * (2 * ring + 1) < target {
        ring += 1;
    }

    if ring > 0 {
        // Within a ring, the distance to the middle of a side repeats every 2r squares
        let side = 2 * ring;
        let offset = (target - (2 * ring - 1) * (2 * ring - 1) - ring).rem_euclid(side);
        part_1_res = ring + offset.min(side - offset);
    }

    // Walk the spiral: the side length grows by one every two turns
    let mut values: HashMap<(i32, i32), i32> = HashMap::new();
    values.insert((0, 0), 1);
    let (mut x, mut y, mut dx, mut dy, mut side) = (0, 0, 1, 0, 1);
    while part_2_res <= target {
        for _ in 0..2 {
            for _ in 0..side {
                x += dx;
                y += dy;
                let mut total = 0;
                for i in -1..=1 {
                    for j in -1..=1 {
                        total += values.get(&(x + i, y + j)).unwrap_or(&0);
                    }
                }
                values.insert((x, y), total);
                if total > target && part_2_res <= target {
                    part_2_res = total;
                }
            }
            (dx, dy) = (-dy, dx);
        }
        side += 1;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
