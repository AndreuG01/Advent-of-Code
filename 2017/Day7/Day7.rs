use std::collections::{HashMap, HashSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

struct Tower {
    weights: HashMap<String, i32>,
    children: HashMap<String, Vec<String>>,
}

impl Tower {
    fn tower_weight(&self, name: &str) -> i32 {
        self.weights[name] + self.children[name].iter().map(|child| self.tower_weight(child)).sum::<i32>()
    }

    fn fixed_weight(&self, name: &str, target: i32) -> i32 {
        let towers: Vec<i32> = self.children[name].iter().map(|child| self.tower_weight(child)).collect();
        // The odd tower out is the only one with a weight nobody else has
        for (child, tower) in self.children[name].iter().zip(&towers) {
            if towers.iter().filter(|other| *other == tower).count() == 1 && towers.len() > 2 {
                let other = towers.iter().find(|other| *other != tower).unwrap();
                return self.fixed_weight(child, *other);
            }
        }
        // The disc above is balanced, so this program is the wrong one
        self.weights[name] + target - self.tower_weight(name)
    }
}

fn main() {
    let file_content = read_text();

    let mut tower = Tower { weights: HashMap::new(), children: HashMap::new() };
    let mut held = HashSet::new();
    for line in file_content.lines() {
        // e.g. "fwft (72) -> ktlj, cntj, xhth"
        let line = line.replace(",", "");
        let words: Vec<&str> = line.split_whitespace().collect();
        let name = words[0].to_string();
        tower.weights.insert(name.clone(), words[1].trim_matches(|c| c == '(' || c == ')').parse().unwrap());
        let above: Vec<String> = words.iter().skip(3).map(|word| word.to_string()).collect();
        held.extend(above.clone());
        tower.children.insert(name, above);
    }

    // The bottom program is the only one nobody holds
    let part_1_res = tower.weights.keys().find(|name| !held.contains(*name)).unwrap().clone();
    let part_2_res = tower.fixed_weight(&part_1_res, tower.tower_weight(&part_1_res));

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
