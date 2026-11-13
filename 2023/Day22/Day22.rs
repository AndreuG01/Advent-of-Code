use std::collections::{BTreeSet, HashMap};

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();

    let mut bricks: Vec<Vec<i64>> = vec![];
    for line in file_content.lines() {
        bricks.push(line.split(|c| c == ',' || c == '~').map(|num| num.parse().unwrap()).collect());
    }

    // Lowest bricks first, so each one falls onto bricks that have already settled
    bricks.sort_by_key(|brick| brick[2].min(brick[5]));

    // (x, y) -> (height of the highest cube, brick it belongs to)
    let mut heights: HashMap<(i64, i64), (i64, usize)> = HashMap::new();
    let mut supported_by: Vec<BTreeSet<usize>> = vec![BTreeSet::new(); bricks.len()]; // supported_by[i] = bricks that hold brick i
    let mut supports: Vec<Vec<usize>> = vec![vec![]; bricks.len()]; // supports[i] = bricks that brick i holds

    for (i, brick) in bricks.iter().enumerate() {
        let (x1, y1, z1, x2, y2, z2) = (brick[0], brick[1], brick[2], brick[3], brick[4], brick[5]);
        let mut columns = vec![];
        for x in x1.min(x2)..=x1.max(x2) {
            for y in y1.min(y2)..=y1.max(y2) {
                columns.push((x, y));
            }
        }

        let floor = columns.iter().map(|column| heights.get(column).map_or(0, |entry| entry.0)).max().unwrap();

        for column in &columns {
            if let Some((height, below)) = heights.get(column) {
                if *height == floor {
                    supported_by[i].insert(*below);
                }
            }
        }
        for below in &supported_by[i] {
            supports[*below].push(i);
        }

        let top = floor + (z2 - z1).abs() + 1;
        for column in columns {
            heights.insert(column, (top, i));
        }
    }

    // A brick is safe if everything it holds has another support
    let part_1_res = supports.iter().filter(|held| held.iter().all(|brick| supported_by[*brick].len() > 1)).count();

    // Part 2: bricks are in falling order, so one pass finds everything that falls
    let mut part_2_res = 0;
    for i in 0..bricks.len() {
        let mut fallen = vec![false; bricks.len()];
        fallen[i] = true;
        for j in i + 1..bricks.len() {
            if !supported_by[j].is_empty() && supported_by[j].iter().all(|brick| fallen[*brick]) {
                fallen[j] = true;
                part_2_res += 1;
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
