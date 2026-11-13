use std::cmp::Reverse;
use std::collections::BinaryHeap;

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

// Distance from a value to the range [low, low + size - 1]
fn axis_distance(value: i64, low: i64, size: i64) -> i64 {
    if value < low {
        low - value
    } else if value > low + size - 1 {
        value - (low + size - 1)
    } else {
        0
    }
}

// Bots that reach at least one point of the cube
fn bots_in_range(bots: &[Vec<i64>], x: i64, y: i64, z: i64, size: i64) -> i64 {
    bots.iter()
        .filter(|bot| axis_distance(bot[0], x, size) + axis_distance(bot[1], y, size) + axis_distance(bot[2], z, size) <= bot[3])
        .count() as i64
}

fn origin_distance(x: i64, y: i64, z: i64, size: i64) -> i64 {
    axis_distance(0, x, size) + axis_distance(0, y, size) + axis_distance(0, z, size)
}

fn main() {
    let file_content = read_text();
    // e.g. "pos=<0,0,0>, r=4" -> (0, 0, 0, 4)
    let bots: Vec<Vec<i64>> = file_content.lines().map(numbers_in).collect();

    let strongest = bots.iter().max_by_key(|bot| bot[3]).unwrap();
    let part_1_res = bots
        .iter()
        .filter(|bot| (0..3).map(|i| (bot[i] - strongest[i]).abs()).sum::<i64>() <= strongest[3])
        .count();

    // A cube big enough for everything, split in 8 again and again. The queue
    // always takes the cube that could hold the most bots, so the first single
    // point to come out is the best one
    let largest = bots.iter().flatten().map(|value| value.abs()).max().unwrap();
    let mut size = 1;
    while size <= largest {
        size *= 2;
    }
    let corner = -size;
    size *= 2;

    let mut queue = BinaryHeap::new();
    queue.push(Reverse((-bots_in_range(&bots, corner, corner, corner, size), origin_distance(corner, corner, corner, size), size, corner, corner, corner)));

    let mut part_2_res = 0;
    while let Some(Reverse((_, distance, size, x, y, z))) = queue.pop() {
        if size == 1 {
            part_2_res = distance;
            break;
        }

        let half = size / 2;
        for dx in [0, half] {
            for dy in [0, half] {
                for dz in [0, half] {
                    let (nx, ny, nz) = (x + dx, y + dy, z + dz);
                    queue.push(Reverse((-bots_in_range(&bots, nx, ny, nz, half), origin_distance(nx, ny, nz, half), half, nx, ny, nz)));
                }
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
