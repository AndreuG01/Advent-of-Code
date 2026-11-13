use std::collections::{HashSet, VecDeque};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Cube = [i32; 3];

const MOVES: [Cube; 6] = [[1, 0, 0], [-1, 0, 0], [0, 1, 0], [0, -1, 0], [0, 0, 1], [0, 0, -1]];

fn neighbors(cube: &Cube) -> Vec<Cube> {
    MOVES.iter().map(|side| [cube[0] + side[0], cube[1] + side[1], cube[2] + side[2]]).collect()
}

fn main() {
    let file_content = read_text();

    let cubes: HashSet<Cube> = file_content
        .lines()
        .map(|line| {
            let nums: Vec<i32> = line.split(',').map(|num| num.parse().unwrap()).collect();
            [nums[0], nums[1], nums[2]]
        })
        .collect();

    let mut part_1_res = 0;
    for cube in &cubes {
        part_1_res += neighbors(cube).iter().filter(|side| !cubes.contains(*side)).count();
    }

    // Part 2: flood the air from outside the droplet, counting each time the water touches lava
    let lowest = cubes.iter().flatten().min().unwrap() - 1;
    let highest = cubes.iter().flatten().max().unwrap() + 1;
    let mut part_2_res = 0;
    let start = [lowest, lowest, lowest];
    let mut water = HashSet::from([start]);
    let mut pending = VecDeque::from([start]);
    while let Some(current) = pending.pop_front() {
        for side in neighbors(&current) {
            if side.iter().any(|value| *value < lowest || *value > highest) {
                continue;
            }
            if cubes.contains(&side) {
                part_2_res += 1;
            } else if water.insert(side) {
                pending.push_back(side);
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
