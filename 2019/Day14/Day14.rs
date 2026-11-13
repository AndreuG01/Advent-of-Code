use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Reactions = HashMap<String, (i64, Vec<(i64, String)>)>;

fn ore_for(reactions: &Reactions, fuel: i64) -> i64 {
    let mut ore = 0;
    let mut leftovers: HashMap<String, i64> = HashMap::new();
    let mut pending = vec![(fuel, "FUEL".to_string())];
    while let Some((mut amount, chemical)) = pending.pop() {
        if chemical == "ORE" {
            ore += amount;
            continue;
        }
        let leftover = leftovers.entry(chemical.clone()).or_insert(0);
        let used = amount.min(*leftover);
        *leftover -= used;
        amount -= used;
        if amount == 0 {
            continue;
        }
        let (quantity, needed) = &reactions[&chemical];
        let times = (amount + quantity - 1) / quantity;
        *leftover += times * quantity - amount;
        for (ingredient_amount, ingredient) in needed {
            pending.push((ingredient_amount * times, ingredient.clone()));
        }
    }
    ore
}

fn parse_amount(text: &str) -> (i64, String) {
    let (amount, name) = text.split_once(' ').unwrap();
    (amount.parse().unwrap(), name.to_string())
}

fn main() {
    // reactions[chemical] = (quantity made, [(quantity needed, ingredient), ...])
    let mut reactions = HashMap::new();
    for line in read_text().lines() {
        let (ingredients, result) = line.split_once(" => ").unwrap();
        let (quantity, chemical) = parse_amount(result);
        reactions.insert(chemical, (quantity, ingredients.split(", ").map(parse_amount).collect()));
    }

    let part_1_res = ore_for(&reactions, 1);

    // The ore grows with the fuel, so binary search the most fuel we can pay for
    let available: i64 = 1000000000000;
    let (mut low, mut high) = (1, available);
    while low < high {
        let middle = (low + high + 1) / 2;
        if ore_for(&reactions, middle) <= available {
            low = middle;
        } else {
            high = middle - 1;
        }
    }
    let part_2_res = low;

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
