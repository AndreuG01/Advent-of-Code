use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Every number in the text, with its sign
fn numbers(text: &str) -> Vec<i64> {
    let mut nums = vec![];
    let mut current = String::new();
    for c in text.chars().chain(" ".chars()) {
        if c.is_ascii_digit() || (c == '-' && current.is_empty()) {
            current.push(c);
        } else {
            if let Ok(num) = current.parse() {
                nums.push(num);
            }
            current.clear();
        }
    }
    nums
}

struct Sensor {
    x: i64,
    y: i64,
    beacon_x: i64,
    beacon_y: i64,
    radius: i64,
}

fn covered(sensors: &[Sensor], x: i64, y: i64) -> bool {
    sensors.iter().any(|sensor| (sensor.x - x).abs() + (sensor.y - y).abs() <= sensor.radius)
}

fn main() {
    let file_content = read_text();

    let sensors: Vec<Sensor> = file_content
        .lines()
        .map(|line| {
            let nums = numbers(line);
            Sensor { x: nums[0], y: nums[1], beacon_x: nums[2], beacon_y: nums[3], radius: (nums[0] - nums[2]).abs() + (nums[1] - nums[3]).abs() }
        })
        .collect();

    let is_example = input_path().contains("example");
    let target_y = if is_example { 10 } else { 2000000 };
    let limit = if is_example { 20 } else { 4000000 };

    // Part 1: join the ranges each sensor covers in the row
    let mut ranges = vec![];
    for sensor in &sensors {
        let reach = sensor.radius - (sensor.y - target_y).abs();
        if reach >= 0 {
            ranges.push((sensor.x - reach, sensor.x + reach));
        }
    }
    ranges.sort();

    let mut part_1_res = 0;
    let mut covered_to = i64::MIN;
    for (from, to) in ranges {
        let from = from.max(covered_to.saturating_add(1));
        if from <= to {
            part_1_res += to - from + 1;
            covered_to = to;
        }
    }
    let beacons_in_row: HashSet<i64> = sensors.iter().filter(|sensor| sensor.beacon_y == target_y).map(|sensor| sensor.beacon_x).collect();
    part_1_res -= beacons_in_row.len() as i64;

    // Part 2: there is only one free spot, so it touches the outside edge of several sensors.
    // Those edges are diagonals, y = x + a or y = -x + b, so try where they cross.
    let mut rising = vec![];
    let mut falling = vec![];
    for sensor in &sensors {
        let edge = sensor.radius + 1;
        rising.push(sensor.y - sensor.x + edge);
        rising.push(sensor.y - sensor.x - edge);
        falling.push(sensor.y + sensor.x + edge);
        falling.push(sensor.y + sensor.x - edge);
    }

    let mut part_2_res = 0;
    for a in &rising {
        for b in &falling {
            if (b - a) % 2 != 0 {
                continue;
            }
            let x = (b - a) / 2;
            let y = (a + b) / 2;
            if x >= 0 && x <= limit && y >= 0 && y <= limit && !covered(&sensors, x, y) {
                part_2_res = x * 4000000 + y;
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
