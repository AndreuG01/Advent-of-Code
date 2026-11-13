use std::collections::{HashMap, HashSet, VecDeque};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Positions are (row, column), so comparing them is comparing in reading order
type Pos = (i32, i32);

fn neighbours(pos: Pos) -> [Pos; 4] {
    // Also in reading order
    [(pos.0 - 1, pos.1), (pos.0, pos.1 - 1), (pos.0, pos.1 + 1), (pos.0 + 1, pos.1)]
}

#[derive(Clone)]
struct Unit {
    kind: char,
    pos: Pos,
    attack: i32,
    hp: i32,
}

fn distances_from(start: Pos, walls: &HashSet<Pos>, occupied: &HashSet<Pos>) -> HashMap<Pos, i32> {
    let mut distances = HashMap::from([(start, 0)]);
    let mut queue = VecDeque::from([start]);
    while let Some(curr) = queue.pop_front() {
        for pos in neighbours(curr) {
            if !walls.contains(&pos) && !occupied.contains(&pos) && !distances.contains_key(&pos) {
                distances.insert(pos, distances[&curr] + 1);
                queue.push_back(pos);
            }
        }
    }
    distances
}

// Where the unit moves to, if it moves at all
fn choose_step(unit_pos: Pos, enemies: &[Pos], walls: &HashSet<Pos>, occupied: &HashSet<Pos>) -> Option<Pos> {
    let around = neighbours(unit_pos);
    if enemies.iter().any(|enemy| around.contains(enemy)) {
        return None;
    }

    let distances = distances_from(unit_pos, walls, occupied);

    // Nearest square, the first in reading order if tied
    let chosen = enemies
        .iter()
        .flat_map(|enemy| neighbours(*enemy))
        .filter(|pos| !walls.contains(pos) && !occupied.contains(pos) && distances.contains_key(pos))
        .min_by_key(|pos| (distances[pos], *pos))?;

    // The first step in reading order among those on a shortest path
    let back = distances_from(chosen, walls, occupied);
    around.iter().filter(|pos| back.contains_key(pos)).min_by_key(|pos| (back[pos], **pos)).copied()
}

// Returns (outcome, whether any elf died)
fn battle(lines: &[&str], elf_attack: i32) -> (i32, bool) {
    let mut walls = HashSet::new();
    let mut units = vec![];
    for (r, line) in lines.iter().enumerate() {
        for (c, cell) in line.chars().enumerate() {
            let pos = (r as i32, c as i32);
            match cell {
                '#' => {
                    walls.insert(pos);
                }
                'E' => units.push(Unit { kind: 'E', pos, attack: elf_attack, hp: 200 }),
                'G' => units.push(Unit { kind: 'G', pos, attack: 3, hp: 200 }),
                _ => {}
            }
        }
    }
    let num_elves = units.iter().filter(|unit| unit.kind == 'E').count();

    let mut rounds = 0;
    loop {
        units.sort_by_key(|unit| unit.pos);
        let mut occupied: HashSet<Pos> = units.iter().map(|unit| unit.pos).collect();

        for i in 0..units.len() {
            if units[i].hp <= 0 {
                continue;
            }

            let kind = units[i].kind;
            let enemies: Vec<usize> = (0..units.len()).filter(|&j| units[j].kind != kind && units[j].hp > 0).collect();
            if enemies.is_empty() {
                let alive: Vec<&Unit> = units.iter().filter(|unit| unit.hp > 0).collect();
                let elf_died = alive.iter().filter(|unit| unit.kind == 'E').count() < num_elves;
                return (rounds * alive.iter().map(|unit| unit.hp).sum::<i32>(), elf_died);
            }

            let enemy_positions: Vec<Pos> = enemies.iter().map(|&j| units[j].pos).collect();
            if let Some(step) = choose_step(units[i].pos, &enemy_positions, &walls, &occupied) {
                occupied.remove(&units[i].pos);
                occupied.insert(step);
                units[i].pos = step;
            }

            let around = neighbours(units[i].pos);
            let target = enemies.iter().filter(|&&j| around.contains(&units[j].pos)).min_by_key(|&&j| (units[j].hp, units[j].pos)).copied();
            if let Some(j) = target {
                units[j].hp -= units[i].attack;
                if units[j].hp <= 0 {
                    occupied.remove(&units[j].pos);
                }
            }
        }

        units.retain(|unit| unit.hp > 0);
        rounds += 1;
    }
}

fn main() {
    let file_content = read_text();
    let lines: Vec<&str> = file_content.lines().collect();

    let (part_1_res, _) = battle(&lines, 3);

    // The lowest attack power that lets the elves win without losses
    let mut elf_attack = 4;
    let part_2_res = loop {
        let (outcome, elf_died) = battle(&lines, elf_attack);
        if !elf_died {
            break outcome;
        }
        elf_attack += 1;
    };

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
