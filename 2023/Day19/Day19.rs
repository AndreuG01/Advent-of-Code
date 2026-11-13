use std::collections::HashMap;

struct Rule {
    category: Option<usize>, // Position in "xmas", None for the last rule of a workflow
    operator: char,
    value: u64,
    target: String,
}

type Workflows = HashMap<String, Vec<Rule>>;

fn is_accepted(workflows: &Workflows, part: &[u64; 4]) -> bool {
    let mut name = "in";
    while name != "A" && name != "R" {
        for rule in &workflows[name] {
            let matches = match rule.category {
                None => true,
                Some(category) => (rule.operator == '<' && part[category] < rule.value) || (rule.operator == '>' && part[category] > rule.value),
            };
            if matches {
                name = &rule.target;
                break;
            }
        }
    }
    name == "A"
}

// ranges[category] = lowest and highest of the parts still in this branch
fn count_accepted(workflows: &Workflows, name: &str, mut ranges: [(u64, u64); 4]) -> u64 {
    if name == "R" {
        return 0;
    }
    if name == "A" {
        return ranges.iter().map(|(low, high)| high - low + 1).product();
    }

    let mut res = 0;
    for rule in &workflows[name] {
        let Some(category) = rule.category else {
            res += count_accepted(workflows, &rule.target, ranges);
            break;
        };

        let (low, high) = ranges[category];
        let (matching, rest) = if rule.operator == '<' {
            ((low, high.min(rule.value - 1)), (low.max(rule.value), high))
        } else {
            ((low.max(rule.value + 1), high), (low, high.min(rule.value)))
        };

        if matching.0 <= matching.1 {
            let mut new_ranges = ranges;
            new_ranges[category] = matching;
            res += count_accepted(workflows, &rule.target, new_ranges);
        }
        if rest.0 > rest.1 {
            break;
        }
        ranges[category] = rest;
    }
    res
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();
    let (workflows_text, parts_text) = file_content.trim().split_once("\n\n").unwrap();

    let mut workflows: Workflows = HashMap::new();
    for line in workflows_text.lines() {
        let (name, rules_text) = line[..line.len() - 1].split_once('{').unwrap();
        let mut rules = vec![];
        for rule in rules_text.split(',') {
            if let Some((condition, target)) = rule.split_once(':') {
                rules.push(Rule {
                    category: "xmas".find(&condition[0..1]),
                    operator: condition.as_bytes()[1] as char,
                    value: condition[2..].parse().unwrap(),
                    target: target.to_string(),
                });
            } else {
                rules.push(Rule { category: None, operator: ' ', value: 0, target: rule.to_string() });
            }
        }
        workflows.insert(name.to_string(), rules);
    }

    let mut part_1_res = 0;
    for line in parts_text.lines() {
        let mut part = [0; 4];
        for rating in line[1..line.len() - 1].split(',') {
            let (category, value) = rating.split_once('=').unwrap();
            part["xmas".find(category).unwrap()] = value.parse().unwrap();
        }

        if is_accepted(&workflows, &part) {
            part_1_res += part.iter().sum::<u64>();
        }
    }

    let part_2_res = count_accepted(&workflows, "in", [(1, 4000); 4]);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
