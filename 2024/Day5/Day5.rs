use std::collections::{HashMap, HashSet, VecDeque};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Rules = HashMap<i32, HashSet<i32>>;

fn part_2(line: &[i32], rules_before: &Rules, rules_after: &Rules) -> i32 {
    let mut good_sorting = vec![]; // Reversed
    let mut queue = VecDeque::new();
    let mut mapping = HashMap::new();
    for v in line {
        let count = line.iter().filter(|other| rules_before.get(v).map_or(false, |rules| rules.contains(other))).count();
        mapping.insert(*v, count);
    }
    for elem in line {
        if mapping[elem] == 0 {
            queue.push_back(*elem);
        }
    }
    while let Some(curr) = queue.pop_front() {
        good_sorting.push(curr);
        if let Some(rules) = rules_after.get(&curr) {
            for val in rules {
                if let Some(count) = mapping.get_mut(val) {
                    *count -= 1;
                    if *count == 0 {
                        queue.push_back(*val);
                    }
                }
            }
        }
    }
    good_sorting[good_sorting.len() / 2]
}

fn part_1(line: &[i32], rules_before: &Rules) -> i32 {
    for i in 0..line.len() {
        if let Some(rules) = rules_before.get(&line[i]) {
            if line[..i].iter().any(|elem| rules.contains(elem)) {
                return 0;
            }
        }
    }
    line[line.len() / 2]
}

fn main() {
    let file_content = read_text();

    let mut rules_after: Rules = HashMap::new();
    let mut rules_before: Rules = HashMap::new();
    let mut part_1_res = 0;
    let mut part_2_res = 0;
    let mut adding_rules = true;
    for line in file_content.lines() {
        if line.is_empty() {
            adding_rules = false;
            continue;
        }
        if adding_rules {
            let (x, y) = line.split_once('|').unwrap();
            let (x, y): (i32, i32) = (x.parse().unwrap(), y.parse().unwrap());
            rules_before.entry(x).or_default().insert(y);
            rules_after.entry(y).or_default().insert(x);
        } else {
            let pages: Vec<i32> = line.split(',').map(|page| page.parse().unwrap()).collect();
            let res = part_1(&pages, &rules_before);
            part_1_res += res;
            if res == 0 {
                part_2_res += part_2(&pages, &rules_before, &rules_after);
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
