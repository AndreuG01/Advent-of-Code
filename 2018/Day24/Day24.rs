use std::collections::HashSet;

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

#[derive(Clone)]
struct Group {
    army: String,
    units: i64,
    hp: i64,
    damage: i64,
    initiative: i64,
    damage_type: String,
    weak: HashSet<String>,
    immune: HashSet<String>,
}

impl Group {
    fn new(army: &str, line: &str) -> Group {
        let numbers = numbers_in(line);
        let words: Vec<&str> = line.split(' ').collect();
        let damage_position = words.iter().position(|word| *word == "damage").unwrap();

        let mut weak = HashSet::new();
        let mut immune = HashSet::new();
        if let (Some(open), Some(close)) = (line.find('('), line.find(')')) {
            for trait_text in line[open + 1..close].split("; ") {
                let (kind, types) = trait_text.split_once(" to ").unwrap();
                let types: HashSet<String> = types.split(", ").map(String::from).collect();
                if kind == "weak" {
                    weak = types;
                } else {
                    immune = types;
                }
            }
        }

        Group {
            army: army.to_string(),
            units: numbers[0],
            hp: numbers[1],
            damage: numbers[2],
            initiative: numbers[3],
            damage_type: words[damage_position - 1].to_string(),
            weak,
            immune,
        }
    }

    fn effective_power(&self) -> i64 {
        self.units * self.damage
    }

    fn damage_to(&self, other: &Group) -> i64 {
        if other.immune.contains(&self.damage_type) {
            0
        } else if other.weak.contains(&self.damage_type) {
            2 * self.effective_power()
        } else {
            self.effective_power()
        }
    }
}

fn read_groups(file_content: &str, boost: i64) -> Vec<Group> {
    let mut groups = vec![];
    for block in file_content.split("\n\n") {
        let mut lines = block.lines();
        let army = lines.next().unwrap().trim_end_matches(':');
        for line in lines {
            let mut group = Group::new(army, line);
            if army == "Immune System" {
                group.damage += boost;
            }
            groups.push(group);
        }
    }
    groups
}

// Returns (the winning army, None if nobody can win, and its units left)
fn fight(file_content: &str, boost: i64) -> (Option<String>, i64) {
    let mut groups = read_groups(file_content, boost);
    while groups.iter().map(|group| &group.army).collect::<HashSet<_>>().len() == 2 {
        // Target selection
        let mut order: Vec<usize> = (0..groups.len()).collect();
        order.sort_by_key(|&i| (-groups[i].effective_power(), -groups[i].initiative));
        let mut targets: Vec<Option<usize>> = vec![None; groups.len()];
        let mut chosen = HashSet::new();
        for &i in &order {
            let group = &groups[i];
            let target = (0..groups.len())
                .filter(|&j| groups[j].army != group.army && !chosen.contains(&j) && group.damage_to(&groups[j]) > 0)
                .max_by_key(|&j| (group.damage_to(&groups[j]), groups[j].effective_power(), groups[j].initiative));
            if let Some(j) = target {
                targets[i] = Some(j);
                chosen.insert(j);
            }
        }

        // Attacking
        order.sort_by_key(|&i| -groups[i].initiative);
        let mut killed = 0;
        for &i in &order {
            if let (true, Some(j)) = (groups[i].units > 0, targets[i]) {
                let losses = (groups[i].damage_to(&groups[j]) / groups[j].hp).min(groups[j].units);
                groups[j].units -= losses;
                killed += losses;
            }
        }

        // Neither side can hurt the other any more
        if killed == 0 {
            return (None, 0);
        }
        groups.retain(|group| group.units > 0);
    }

    (Some(groups[0].army.clone()), groups.iter().map(|group| group.units).sum())
}

fn main() {
    let file_content = read_text();

    let (_, part_1_res) = fight(&file_content, 0);

    let mut boost = 1;
    let part_2_res = loop {
        let (winner, units) = fight(&file_content, boost);
        if winner.as_deref() == Some("Immune System") {
            break units;
        }
        boost += 1;
    };

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
