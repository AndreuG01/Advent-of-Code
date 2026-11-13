fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const WALL: i32 = -2;
const EMPTY: i32 = -1;

// Runs the robot on the map with every tile `width` cells wide, and returns the sum of the box coordinates
fn simulate(grid: &[&[u8]], movements: &str, width: usize) -> i64 {
    // cells[x][y] is a wall, empty, or the index of the box on it
    let mut cells = vec![vec![EMPTY; grid[0].len() * width]; grid.len()];
    let mut boxes: Vec<Vec<(usize, usize)>> = vec![];
    let (mut curr_x, mut curr_y) = (0, 0);
    for (x, line) in grid.iter().enumerate() {
        for (y, &tile) in line.iter().enumerate() {
            if tile == b'@' {
                curr_x = x;
                curr_y = y * width;
            } else if tile == b'#' {
                for i in 0..width {
                    cells[x][y * width + i] = WALL;
                }
            } else if tile == b'O' {
                let mut positions = vec![];
                for i in 0..width {
                    positions.push((x, y * width + i));
                    cells[x][y * width + i] = boxes.len() as i32;
                }
                boxes.push(positions);
            }
        }
    }

    for direction in movements.chars() {
        let (dx, dy): (i32, i32) = match direction {
            '<' => (0, -1),
            '^' => (-1, 0),
            '>' => (0, 1),
            _ => (1, 0),
        };
        let step = |x: usize, y: usize| ((x as i32 + dx) as usize, (y as i32 + dy) as usize);
        let (new_x, new_y) = step(curr_x, curr_y);
        if cells[new_x][new_y] == WALL {
            continue;
        }

        // Every box pushed by the robot or by another pushed box moves, unless one of them hits a wall
        let mut can_move = true;
        let mut update_boxes = vec![];
        if cells[new_x][new_y] != EMPTY {
            update_boxes.push(cells[new_x][new_y]);
        }
        let mut i = 0;
        while i < update_boxes.len() && can_move {
            for &(x, y) in &boxes[update_boxes[i] as usize] {
                let (next_x, next_y) = step(x, y);
                let touching = cells[next_x][next_y];
                if touching == WALL {
                    can_move = false;
                } else if touching != EMPTY && !update_boxes.contains(&touching) {
                    update_boxes.push(touching);
                }
            }
            i += 1;
        }
        if !can_move {
            continue;
        }

        for &idx in &update_boxes {
            for &(x, y) in &boxes[idx as usize] {
                cells[x][y] = EMPTY;
            }
        }
        for &idx in &update_boxes {
            for position in boxes[idx as usize].iter_mut() {
                *position = step(position.0, position.1);
                cells[position.0][position.1] = idx;
            }
        }
        curr_x = new_x;
        curr_y = new_y;
    }

    boxes.iter().map(|positions| (positions[0].0 * 100 + positions[0].1) as i64).sum()
}

fn main() {
    let file_content = read_text();
    let (grid, tmp_movements) = file_content.split_once("\n\n").unwrap();
    let grid: Vec<&[u8]> = grid.lines().map(|line| line.as_bytes()).collect();
    let movements: String = tmp_movements.lines().collect();

    println!("Part 1 res: {}", simulate(&grid, &movements, 1));
    println!("Part 2 res: {}", simulate(&grid, &movements, 2));
}
