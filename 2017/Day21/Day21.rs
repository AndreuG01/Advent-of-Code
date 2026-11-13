use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Pattern = Vec<Vec<char>>;

fn rotate(pattern: &Pattern) -> Pattern {
    let size = pattern.len();
    (0..size).map(|row| (0..size).map(|col| pattern[size - 1 - col][row]).collect()).collect()
}

fn parse(text: &str) -> Pattern {
    text.split('/').map(|row| row.chars().collect()).collect()
}

fn enhance(grid: &Pattern, rules: &HashMap<Pattern, Pattern>) -> Pattern {
    let block = if grid.len() % 2 == 0 { 2 } else { 3 };
    let mut new_grid = vec![];
    for top in (0..grid.len()).step_by(block) {
        let mut new_rows: Pattern = vec![vec![]; block + 1];
        for left in (0..grid.len()).step_by(block) {
            let square: Pattern = (0..block).map(|i| grid[top + i][left..left + block].to_vec()).collect();
            for (i, row) in rules[&square].iter().enumerate() {
                new_rows[i].extend(row);
            }
        }
        new_grid.extend(new_rows);
    }
    new_grid
}

fn pixels_on(grid: &Pattern) -> usize {
    grid.iter().map(|row| row.iter().filter(|&&pixel| pixel == '#').count()).sum()
}

fn main() {
    let file_content = read_text();

    // Store every rotation and flip of each rule, so a lookup is enough
    let mut rules = HashMap::new();
    for line in file_content.lines() {
        let (source, result) = line.split_once(" => ").unwrap();
        let mut pattern = parse(source);
        let result = parse(result);
        for _ in 0..4 {
            pattern = rotate(&pattern);
            rules.insert(pattern.clone(), result.clone());
            let flipped: Pattern = pattern.iter().rev().cloned().collect();
            rules.insert(flipped, result.clone());
        }
    }

    // The example only has rules for two enhancements
    let example = input_path().contains("example");
    let part_1_iterations = if example { 2 } else { 5 };
    let part_2_iterations = if example { 2 } else { 18 };

    let mut part_1_res = 0;
    let mut grid = parse(".#./..#/###");
    for iteration in 1..=part_2_iterations {
        grid = enhance(&grid, &rules);
        if iteration == part_1_iterations {
            part_1_res = pixels_on(&grid);
        }
    }
    let part_2_res = pixels_on(&grid);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
