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

struct Blueprint {
    id: i64,
    ore_ore: i64,
    clay_ore: i64,
    obsidian_ore: i64,
    obsidian_clay: i64,
    geode_ore: i64,
    geode_obsidian: i64,
}

fn ceil_div(a: i64, b: i64) -> i64 {
    if a <= 0 { 0 } else { (a + b - 1) / b }
}

// Instead of going minute by minute, decide which robot to build next and jump to when it is ready.
// A geode robot is counted as all the geodes it will open, so geodes need no other state.
fn search(b: &Blueprint, time: i64, ore: i64, clay: i64, obsidian: i64, ore_robots: i64, clay_robots: i64, obsidian_robots: i64, geodes: i64, best: &mut i64) {
    *best = (*best).max(geodes);
    // Even building a geode robot every minute from now on would not be enough
    if geodes + time * (time - 1) / 2 <= *best {
        return;
    }

    if obsidian_robots > 0 {
        let wait = ceil_div(b.geode_ore - ore, ore_robots).max(ceil_div(b.geode_obsidian - obsidian, obsidian_robots)) + 1;
        if wait < time {
            search(b, time - wait, ore + ore_robots * wait - b.geode_ore, clay + clay_robots * wait,
                   obsidian + obsidian_robots * wait - b.geode_obsidian, ore_robots, clay_robots, obsidian_robots, geodes + time - wait, best);
        }
    }
    if clay_robots > 0 && obsidian_robots < b.geode_obsidian {
        let wait = ceil_div(b.obsidian_ore - ore, ore_robots).max(ceil_div(b.obsidian_clay - clay, clay_robots)) + 1;
        if wait < time {
            search(b, time - wait, ore + ore_robots * wait - b.obsidian_ore, clay + clay_robots * wait - b.obsidian_clay,
                   obsidian + obsidian_robots * wait, ore_robots, clay_robots, obsidian_robots + 1, geodes, best);
        }
    }
    // No need for more robots of a type than what can be spent in a minute
    if clay_robots < b.obsidian_clay {
        let wait = ceil_div(b.clay_ore - ore, ore_robots) + 1;
        if wait < time {
            search(b, time - wait, ore + ore_robots * wait - b.clay_ore, clay + clay_robots * wait,
                   obsidian + obsidian_robots * wait, ore_robots, clay_robots + 1, obsidian_robots, geodes, best);
        }
    }
    if ore_robots < b.ore_ore.max(b.clay_ore).max(b.obsidian_ore).max(b.geode_ore) {
        let wait = ceil_div(b.ore_ore - ore, ore_robots) + 1;
        if wait < time {
            search(b, time - wait, ore + ore_robots * wait - b.ore_ore, clay + clay_robots * wait,
                   obsidian + obsidian_robots * wait, ore_robots + 1, clay_robots, obsidian_robots, geodes, best);
        }
    }
}

fn most_geodes(blueprint: &Blueprint, time: i64) -> i64 {
    let mut best = 0;
    search(blueprint, time, 0, 0, 0, 1, 0, 0, 0, &mut best);
    best
}

fn main() {
    let file_content = read_text();

    // Every blueprint has 7 numbers, whatever the line breaks are
    let blueprints: Vec<Blueprint> = numbers(&file_content)
        .chunks(7)
        .map(|nums| Blueprint { id: nums[0], ore_ore: nums[1], clay_ore: nums[2], obsidian_ore: nums[3], obsidian_clay: nums[4], geode_ore: nums[5], geode_obsidian: nums[6] })
        .collect();

    let part_1_res: i64 = blueprints.iter().map(|blueprint| blueprint.id * most_geodes(blueprint, 24)).sum();
    let part_2_res: i64 = blueprints.iter().take(3).map(|blueprint| most_geodes(blueprint, 32)).product();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
