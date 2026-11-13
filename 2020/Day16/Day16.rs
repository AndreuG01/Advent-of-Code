use std::collections::{HashMap, HashSet};
use std::env;
use std::fs;

type Rule = (String, [i64; 4]);

fn fits(value: i64, rule: &Rule) -> bool {
    let limits = rule.1;
    (limits[0] <= value && value <= limits[1]) || (limits[2] <= value && value <= limits[3])
}

fn parse_ticket(line: &str) -> Vec<i64> {
    line.split(',').map(|val| val.parse().unwrap()).collect()
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let blocks: Vec<&str> = file_content.trim().split("\n\n").collect();

    let mut rules: Vec<Rule> = Vec::new();
    for line in blocks[0].lines() {
        // e.g. "class: 1-3 or 5-7"
        let (field, ranges) = line.split_once(": ").unwrap();
        let limits: Vec<i64> = ranges
            .split(" or ")
            .flat_map(|range| range.split('-'))
            .map(|val| val.parse().unwrap())
            .collect();
        rules.push((field.to_string(), [limits[0], limits[1], limits[2], limits[3]]));
    }

    let my_ticket = parse_ticket(blocks[1].lines().nth(1).unwrap());
    let nearby_tickets: Vec<Vec<i64>> = blocks[2].lines().skip(1).map(parse_ticket).collect();

    let mut part_1_res = 0;
    let mut part_2_res = 1;

    let mut valid_tickets = Vec::new();
    for ticket in nearby_tickets {
        let invalid: Vec<i64> = ticket
            .iter()
            .copied()
            .filter(|&value| !rules.iter().any(|rule| fits(value, rule)))
            .collect();
        part_1_res += invalid.iter().sum::<i64>();
        if invalid.is_empty() {
            valid_tickets.push(ticket);
        }
    }

    // Part 2: each field starts with the positions where all the tickets fit...
    let mut candidates: Vec<HashSet<usize>> = rules
        .iter()
        .map(|rule| {
            (0..my_ticket.len())
                .filter(|&position| valid_tickets.iter().all(|ticket| fits(ticket[position], rule)))
                .collect()
        })
        .collect();

    // ...and a field with only one position left takes it from the others
    let mut positions: HashMap<usize, usize> = HashMap::new();
    while positions.len() < rules.len() {
        for i in 0..rules.len() {
            if candidates[i].len() == 1 {
                let position = *candidates[i].iter().next().unwrap();
                positions.insert(i, position);
                for other in candidates.iter_mut() {
                    other.remove(&position);
                }
            }
        }
    }

    for (&rule, &position) in &positions {
        if rules[rule].0.starts_with("departure") {
            part_2_res *= my_ticket[position];
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
