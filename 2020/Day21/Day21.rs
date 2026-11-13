use std::collections::{BTreeMap, HashSet};
use std::env;
use std::fs;

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();

    let mut foods: Vec<Vec<&str>> = Vec::new();
    // An allergen can only be in the ingredients that all its foods share
    let mut candidates: BTreeMap<&str, HashSet<&str>> = BTreeMap::new();

    for line in file_content.lines() {
        // e.g. "mxmxvkd kfcds sqjhc nhms (contains dairy, fish)"
        let (ingredients, allergens) = line.trim_end_matches(')').split_once(" (contains ").unwrap();
        let ingredients: Vec<&str> = ingredients.split(' ').collect();
        let food: HashSet<&str> = ingredients.iter().copied().collect();
        for allergen in allergens.split(", ") {
            match candidates.get_mut(allergen) {
                Some(options) => options.retain(|ingredient| food.contains(ingredient)),
                None => {
                    candidates.insert(allergen, food.clone());
                }
            }
        }
        foods.push(ingredients);
    }

    let dangerous: HashSet<&str> = candidates.values().flatten().copied().collect();
    let part_1_res = foods.iter().flatten().filter(|ingredient| !dangerous.contains(*ingredient)).count();

    // Part 2: an allergen with only one ingredient left takes it from the others
    let mut found: BTreeMap<&str, &str> = BTreeMap::new(); // sorted by allergen
    while found.len() < candidates.len() {
        let allergens: Vec<&str> = candidates.keys().copied().collect();
        for allergen in allergens {
            if candidates[allergen].len() == 1 {
                let ingredient = *candidates[allergen].iter().next().unwrap();
                found.insert(allergen, ingredient);
                for options in candidates.values_mut() {
                    options.remove(ingredient);
                }
            }
        }
    }

    let part_2_res = found.values().copied().collect::<Vec<&str>>().join(",");

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
