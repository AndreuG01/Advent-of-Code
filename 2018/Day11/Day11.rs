fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const SIZE: usize = 300;

fn power_level(x: i64, y: i64, serial: i64) -> i64 {
    let rack_id = x + 10;
    let power = (rack_id * y + serial) * rack_id;
    (power / 100) % 10 - 5
}

fn best_square(sums: &[Vec<i64>], size: usize) -> (i64, usize, usize) {
    let mut best = (-1000000000, 0, 0);
    for y in 1..=SIZE - size + 1 {
        for x in 1..=SIZE - size + 1 {
            let total = sums[y + size - 1][x + size - 1] - sums[y - 1][x + size - 1] - sums[y + size - 1][x - 1] + sums[y - 1][x - 1];
            if total > best.0 {
                best = (total, x, y);
            }
        }
    }
    best
}

fn main() {
    let serial: i64 = read_text().parse().unwrap();

    // sums[y][x] = total power of the rectangle from (1, 1) to (x, y), so that the
    // total of any square takes four lookups
    let mut sums = vec![vec![0; SIZE + 1]; SIZE + 1];
    for y in 1..=SIZE {
        for x in 1..=SIZE {
            sums[y][x] = power_level(x as i64, y as i64, serial) + sums[y - 1][x] + sums[y][x - 1] - sums[y - 1][x - 1];
        }
    }

    let (_, x, y) = best_square(&sums, 3);
    let part_1_res = format!("{},{}", x, y);

    let mut part_2_res = String::new();
    let mut best_total = -1000000000;
    for size in 1..=SIZE {
        let (total, x, y) = best_square(&sums, size);
        if total > best_total {
            best_total = total;
            part_2_res = format!("{},{},{}", x, y, size);
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
