type Pattern = Vec<Vec<u8>>;
type Reflection = (Option<usize>, Option<usize>); // (vertical, horizontal)

fn transpose(pattern: &Pattern) -> Pattern {
    (0..pattern[0].len()).map(|j| pattern.iter().map(|row| row[j]).collect()).collect()
}

fn vertical_reflection(pattern: &Pattern, col: usize) -> bool {
    let num_cols = pattern[0].len() as i64;
    for row in pattern {
        for j in 0..num_cols {
            let sym_col = col as i64 * 2 + 1 - j;
            if 0 <= sym_col && sym_col < num_cols && row[j as usize] != row[sym_col as usize] {
                return false;
            }
        }
    }
    true
}

fn process_pattern(pattern: &Pattern, avoid: Reflection) -> Reflection {
    let vert = (0..pattern[0].len() - 1).find(|col| Some(*col) != avoid.0 && vertical_reflection(pattern, *col));

    let transposed_pattern = transpose(pattern);
    let hor = (0..pattern.len() - 1).find(|row| Some(*row) != avoid.1 && vertical_reflection(&transposed_pattern, *row));

    (vert, hor)
}

fn compute_score(pat: Reflection) -> usize {
    match pat {
        (Some(vert), _) => vert + 1,
        (None, Some(hor)) => (hor + 1) * 100,
        _ => 0,
    }
}

fn process_pattern2(pattern: &Pattern) -> usize {
    let pat = process_pattern(pattern, (None, None));

    for i in 0..pattern.len() {
        for j in 0..pattern[0].len() {
            let mut copy_pat = pattern.clone();
            copy_pat[i][j] = if pattern[i][j] == b'.' { b'#' } else { b'.' };

            let pat2 = process_pattern(&copy_pat, pat);
            if pat2 != (None, None) {
                return compute_score(pat2);
            }
        }
    }
    0
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();

    let mut part1_res = 0;
    let mut part2_res = 0;

    for block in file_content.trim().split("\n\n") {
        let pattern: Pattern = block.lines().map(|line| line.as_bytes().to_vec()).collect();
        part1_res += compute_score(process_pattern(&pattern, (None, None)));
        part2_res += process_pattern2(&pattern);
    }

    println!("Part 1 res: {}", part1_res);
    println!("Part 2 res: {}", part2_res);
}
