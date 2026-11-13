use std::collections::{BTreeMap, HashMap, HashSet, VecDeque};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Point = (usize, usize);

struct Maze {
    grid: Vec<Vec<char>>,
    portals: HashMap<Point, (Point, i32)>, // portals[cell] = (where it leads, how the level changes)
    start: Point,
    end: Point,
}

fn shortest_path(maze: &Maze, recursive: bool) -> i32 {
    let mut queue = VecDeque::from([(maze.start, 0, 0)]);
    let mut seen = HashSet::from([(maze.start, 0)]);
    while let Some((cell, level, steps)) = queue.pop_front() {
        if cell == maze.end && level == 0 {
            return steps;
        }
        let (x, y) = cell;
        let mut moves = vec![];
        for (nx, ny) in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)] {
            if maze.grid[ny][nx] == '.' {
                moves.push(((nx, ny), level));
            }
        }
        if let Some(&(target, change)) = maze.portals.get(&cell) {
            if !recursive {
                moves.push((target, 0));
            } else if 0 <= level + change && level + change <= maze.portals.len() as i32 {
                moves.push((target, level + change));
            }
        }
        for state in moves {
            if seen.insert(state) {
                queue.push_back((state.0, state.1, steps + 1));
            }
        }
    }
    0
}

fn main() {
    // trim_end keeps the spaces at the start of the lines, which matter here
    let file_content = read_text();
    let mut grid: Vec<Vec<char>> = file_content.split('\n').map(|line| line.chars().collect()).collect();
    let height = grid.len();
    let width = grid.iter().map(|line| line.len()).max().unwrap();
    for line in grid.iter_mut() {
        line.resize(width, ' ');
    }

    // labels[name] = the open cells next to that label
    let is_upper = |x: usize, y: usize| x < width && y < height && grid[y][x].is_ascii_uppercase();
    let mut labels: BTreeMap<String, Vec<Point>> = BTreeMap::new();
    for y in 0..height {
        for x in 0..width {
            if !is_upper(x, y) {
                continue;
            }
            // Each label is read once, from its first letter
            let (name, cell);
            if is_upper(x + 1, y) {
                name = format!("{}{}", grid[y][x], grid[y][x + 1]);
                cell = if x + 2 < width && grid[y][x + 2] == '.' { (x + 2, y) } else { (x - 1, y) };
            } else if is_upper(x, y + 1) {
                name = format!("{}{}", grid[y][x], grid[y + 1][x]);
                cell = if y + 2 < height && grid[y + 2][x] == '.' { (x, y + 2) } else { (x, y - 1) };
            } else {
                continue;
            }
            labels.entry(name).or_default().push(cell);
        }
    }

    let is_outer = |cell: Point| cell.0 == 2 || cell.1 == 2 || cell.0 == width - 3 || cell.1 == height - 3;
    let mut portals = HashMap::new();
    for cells in labels.values() {
        if cells.len() == 2 {
            portals.insert(cells[0], (cells[1], if is_outer(cells[0]) { -1 } else { 1 }));
            portals.insert(cells[1], (cells[0], if is_outer(cells[1]) { -1 } else { 1 }));
        }
    }

    let start = labels["AA"][0];
    let end = labels["ZZ"][0];
    let maze = Maze { grid, portals, start, end };

    println!("Part 1 res: {}", shortest_path(&maze, false));
    println!("Part 2 res: {}", shortest_path(&maze, true));
}
