fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn safe_tiles(first_row: &str, num_rows: usize) -> usize {
    let width = first_row.len();
    // One extra safe tile on each side, so the walls need no special case
    let mut row = vec![false; width + 2];
    let mut next_row = row.clone();
    for (i, tile) in first_row.chars().enumerate() {
        row[i + 1] = tile == '^';
    }

    let mut safe = 0;
    for _ in 0..num_rows {
        for i in 1..=width {
            if !row[i] {
                safe += 1;
            }
            // All four rules of the puzzle say the same: a tile is a trap when its
            // left and right tiles differ
            next_row[i] = row[i - 1] != row[i + 1];
        }
        std::mem::swap(&mut row, &mut next_row);
    }
    safe
}

fn main() {
    let file_content = read_text();

    // The example has fewer rows
    let rows = if input_path().contains("example") { 10 } else { 40 };

    println!("Part 1 res: {}", safe_tiles(&file_content, rows));
    println!("Part 2 res: {}", safe_tiles(&file_content, 400000));
}
