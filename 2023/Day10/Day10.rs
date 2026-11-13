type Pos = (i64, i64);

// The (row, column) movements of each pipe
fn pipe_ends(tile: u8) -> Vec<Pos> {
    match tile {
        b'|' => vec![(-1, 0), (1, 0)],
        b'-' => vec![(0, -1), (0, 1)],
        b'L' => vec![(-1, 0), (0, 1)],
        b'J' => vec![(-1, 0), (0, -1)],
        b'7' => vec![(1, 0), (0, -1)],
        b'F' => vec![(1, 0), (0, 1)],
        _ => vec![],
    }
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let text = std::fs::read_to_string(path).unwrap();
    let file_content: Vec<&[u8]> = text.lines().map(|line| line.as_bytes()).collect();

    let num_rows = file_content.len() as i64;
    let num_cols = file_content[0].len() as i64;

    let mut start = (0, 0);
    for (i, line) in file_content.iter().enumerate() {
        if let Some(col) = line.iter().position(|c| *c == b'S') {
            start = (i as i64, col as i64);
        }
    }

    // A neighbour is part of the loop if one of its ends points back to S
    let mut direction = (0, 0);
    for candidate in [(-1, 0), (1, 0), (0, -1), (0, 1)] {
        let row = start.0 + candidate.0;
        let col = start.1 + candidate.1;
        if row < 0 || row >= num_rows || col < 0 || col >= num_cols {
            continue;
        }
        if pipe_ends(file_content[row as usize][col as usize]).contains(&(-candidate.0, -candidate.1)) {
            direction = candidate;
            break;
        }
    }

    // Walk the loop until we are back at S
    let mut path_loop: Vec<Pos> = vec![start];
    let mut pos = (start.0 + direction.0, start.1 + direction.1);
    while pos != start {
        path_loop.push(pos);
        let ends = pipe_ends(file_content[pos.0 as usize][pos.1 as usize]);
        // Leave through the end we did not come from
        let came_from = (-direction.0, -direction.1);
        direction = if ends[0] == came_from { ends[1] } else { ends[0] };
        pos = (pos.0 + direction.0, pos.1 + direction.1);
    }

    let length = path_loop.len() as i64;
    let part_1_res = length / 2;

    // Shoelace formula for the area of the loop, and Pick's theorem to go from the
    // area to the number of tiles inside it
    let mut area = 0;
    for i in 0..path_loop.len() {
        let a = path_loop[i];
        let b = path_loop[(i + 1) % path_loop.len()];
        area += a.0 * b.1 - b.0 * a.1;
    }
    let part_2_res = area.abs() / 2 - length / 2 + 1;

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
