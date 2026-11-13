use std::collections::BTreeMap;
use std::f64::consts::PI;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Point = (i32, i32);

fn gcd(a: i32, b: i32) -> i32 {
    if b == 0 { a.abs() } else { gcd(b, a % b) }
}

fn by_direction(asteroids: &[Point], station: Point) -> BTreeMap<Point, Vec<Point>> {
    // Asteroids in the same direction hide each other: only the closest is visible
    let mut directions: BTreeMap<Point, Vec<Point>> = BTreeMap::new();
    for &asteroid in asteroids {
        if asteroid == station {
            continue;
        }
        let dx = asteroid.0 - station.0;
        let dy = asteroid.1 - station.1;
        let divisor = gcd(dx, dy);
        directions.entry((dx / divisor, dy / divisor)).or_default().push(asteroid);
    }
    directions
}

fn clockwise_angle(direction: Point) -> f64 {
    // 0 is straight up, and y grows downwards
    let angle = (direction.0 as f64).atan2(-direction.1 as f64);
    if angle >= 0.0 { angle } else { angle + 2.0 * PI }
}

fn main() {
    let mut asteroids = vec![];
    for (y, line) in read_text().lines().enumerate() {
        for (x, c) in line.chars().enumerate() {
            if c == '#' {
                asteroids.push((x as i32, y as i32));
            }
        }
    }

    let mut station = asteroids[0];
    let mut part_1_res = 0;
    for &asteroid in &asteroids {
        let visible = by_direction(&asteroids, asteroid).len();
        if visible > part_1_res {
            part_1_res = visible;
            station = asteroid;
        }
    }

    // The n-th asteroid in a direction is vaporized on the n-th turn of the laser
    let mut vaporized = vec![];
    for (direction, mut group) in by_direction(&asteroids, station) {
        group.sort_by_key(|asteroid| (asteroid.0 - station.0).abs() + (asteroid.1 - station.1).abs());
        for (turn, asteroid) in group.into_iter().enumerate() {
            vaporized.push((turn, clockwise_angle(direction), asteroid));
        }
    }
    vaporized.sort_by(|a, b| a.0.cmp(&b.0).then(a.1.partial_cmp(&b.1).unwrap()));

    let mut part_2_res = 0;
    if vaporized.len() >= 200 {
        let (x, y) = vaporized[199].2;
        part_2_res = x * 100 + y;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
