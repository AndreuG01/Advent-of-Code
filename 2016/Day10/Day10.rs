use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    let mut part_1_res = 0;

    // The chips part 1 asks about: the example uses other values
    let wanted = if input_path().contains("example") { (2, 5) } else { (17, 61) };

    let mut bots: HashMap<i32, Vec<i32>> = HashMap::new();
    let mut outputs: HashMap<i32, Vec<i32>> = HashMap::new();
    let mut rules = HashMap::new();
    for line in file_content.lines() {
        let words: Vec<&str> = line.split(' ').collect();
        if words[0] == "value" {
            // e.g. "value 5 goes to bot 2"
            bots.entry(words[5].parse().unwrap()).or_default().push(words[1].parse().unwrap());
        } else {
            // e.g. "bot 2 gives low to bot 1 and high to output 0"
            let low = (words[5].to_string(), words[6].parse::<i32>().unwrap());
            let high = (words[10].to_string(), words[11].parse::<i32>().unwrap());
            rules.insert(words[1].parse::<i32>().unwrap(), [low, high]);
        }
    }

    // Only a bot holding two chips can act, and each bot does so exactly once
    let mut ready: Vec<i32> = bots.iter().filter(|(_, held)| held.len() == 2).map(|(&bot, _)| bot).collect();
    while let Some(bot) = ready.pop() {
        let held = std::mem::take(bots.get_mut(&bot).unwrap());
        let (low, high) = (*held.iter().min().unwrap(), *held.iter().max().unwrap());
        if (low, high) == wanted {
            part_1_res = bot;
        }

        for ((kind, target), value) in rules[&bot].iter().zip([low, high]) {
            if kind == "bot" {
                let chips = bots.entry(*target).or_default();
                chips.push(value);
                if chips.len() == 2 {
                    ready.push(*target);
                }
            } else {
                outputs.entry(*target).or_default().push(value);
            }
        }
    }

    let part_2_res = outputs[&0][0] * outputs[&1][0] * outputs[&2][0];

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
