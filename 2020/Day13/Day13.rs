use std::env;
use std::fs;

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let lines: Vec<&str> = file_content.lines().collect();
    let earliest: i64 = lines[0].parse().unwrap();

    // (position in the list, bus ID), ignoring the buses out of service
    let buses: Vec<(i64, i64)> = lines[1]
        .split(',')
        .enumerate()
        .filter(|(_, bus)| *bus != "x")
        .map(|(i, bus)| (i as i64, bus.parse().unwrap()))
        .collect();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    let mut best_wait = -1;
    for &(_, bus) in &buses {
        let wait = (bus - earliest % bus) % bus;
        if best_wait == -1 || wait < best_wait {
            best_wait = wait;
            part_1_res = bus * wait;
        }
    }

    // Part 2: once a timestamp works for some buses, it works again every lcm of them
    // (the IDs are prime, so their product), so each new bus is found jumping by that step
    let mut step = 1;
    for &(position, bus) in &buses {
        while (part_2_res + position) % bus != 0 {
            part_2_res += step;
        }
        step *= bus;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
