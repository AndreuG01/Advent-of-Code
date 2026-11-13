fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn fuel_for(mass: i64) -> i64 {
    mass / 3 - 2
}

fn total_fuel(mass: i64) -> i64 {
    // The fuel also has mass, so keep adding fuel until it needs none
    let mut total = 0;
    let mut fuel = fuel_for(mass);
    while fuel > 0 {
        total += fuel;
        fuel = fuel_for(fuel);
    }
    total
}

fn main() {
    let mut part_1_res = 0;
    let mut part_2_res = 0;
    for line in read_text().lines() {
        let mass: i64 = line.parse().unwrap();
        part_1_res += fuel_for(mass);
        part_2_res += total_fuel(mass);
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
