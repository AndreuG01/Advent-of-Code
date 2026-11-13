fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Returns how many trees are seen and if the view reaches the edge
fn look(curr_tree: u8, line_of_trees: impl Iterator<Item = u8>) -> (i32, bool) {
    let mut score = 0;
    for tree in line_of_trees {
        score += 1;
        if tree >= curr_tree {
            return (score, false);
        }
    }
    (score, true)
}

fn main() {
    let file_content = read_text();

    let trees: Vec<Vec<u8>> = file_content.lines().map(|line| line.bytes().collect()).collect();
    let rows = trees.len();
    let columns = trees[0].len();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for i in 0..rows {
        for j in 0..columns {
            let curr_tree = trees[i][j];
            let left = look(curr_tree, (0..j).rev().map(|col| trees[i][col]));
            let right = look(curr_tree, (j + 1..columns).map(|col| trees[i][col]));
            let top = look(curr_tree, (0..i).rev().map(|row| trees[row][j]));
            let bottom = look(curr_tree, (i + 1..rows).map(|row| trees[row][j]));

            part_2_res = part_2_res.max(left.0 * right.0 * top.0 * bottom.0);
            if left.1 || right.1 || top.1 || bottom.1 {
                part_1_res += 1;
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
