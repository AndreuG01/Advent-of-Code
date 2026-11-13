use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Area = Vec<Vec<char>>;

fn next_minute(area: &Area) -> Area {
    let (height, width) = (area.len(), area[0].len());
    let mut new_area = area.clone();
    for y in 0..height {
        for x in 0..width {
            let mut trees = 0;
            let mut yards = 0;
            for j in y.saturating_sub(1)..(y + 2).min(height) {
                for i in x.saturating_sub(1)..(x + 2).min(width) {
                    if (i, j) != (x, y) {
                        trees += (area[j][i] == '|') as i32;
                        yards += (area[j][i] == '#') as i32;
                    }
                }
            }
            let acre = area[y][x];
            new_area[y][x] = if acre == '.' && trees >= 3 {
                '|'
            } else if acre == '|' && yards >= 3 {
                '#'
            } else if acre == '#' && !(yards >= 1 && trees >= 1) {
                '.'
            } else {
                acre
            };
        }
    }
    new_area
}

fn resource_value(area: &Area) -> usize {
    let count = |kind: char| area.iter().flatten().filter(|&&acre| acre == kind).count();
    count('|') * count('#')
}

fn main() {
    let file_content = read_text();
    let mut area: Area = file_content.lines().map(|line| line.chars().collect()).collect();

    const MINUTES: usize = 1000000000;

    // The area ends up repeating, so the far future is somewhere in the loop
    let mut seen = HashMap::new();
    let mut history = vec![];
    let mut minute = 0;
    while !seen.contains_key(&area) {
        seen.insert(area.clone(), minute);
        history.push(area.clone());
        area = next_minute(&area);
        minute += 1;
    }

    let loop_start = seen[&area];
    let loop_length = minute - loop_start;

    println!("Part 1 res: {}", resource_value(&history[10]));
    println!("Part 2 res: {}", resource_value(&history[loop_start + (MINUTES - loop_start) % loop_length]));
}
