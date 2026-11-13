use std::collections::HashMap;

type Pos = (i64, i64);
type Graph = Vec<Vec<(usize, i64)>>; // Junction -> (junction, length)

const ALL_DIRECTIONS: [Pos; 4] = [(-1, 0), (1, 0), (0, -1), (0, 1)];

fn neighbours(grid: &[&[u8]], pos: Pos, use_slopes: bool) -> Vec<Pos> {
    let tile = grid[pos.0 as usize][pos.1 as usize];
    let directions: Vec<Pos> = match tile {
        b'^' if use_slopes => vec![(-1, 0)],
        b'v' if use_slopes => vec![(1, 0)],
        b'<' if use_slopes => vec![(0, -1)],
        b'>' if use_slopes => vec![(0, 1)],
        _ => ALL_DIRECTIONS.to_vec(),
    };

    let mut res = vec![];
    for (row_dir, col_dir) in directions {
        let (new_row, new_col) = (pos.0 + row_dir, pos.1 + col_dir);
        if 0 <= new_row && (new_row as usize) < grid.len() && 0 <= new_col && (new_col as usize) < grid[0].len()
            && grid[new_row as usize][new_col as usize] != b'#' {
            res.push((new_row, new_col));
        }
    }
    res
}

// The map is made of long corridors: keep only the junctions and the length of the
// corridors between them. The start is junction 0 and the end is junction 1
fn build_graph(grid: &[&[u8]], start: Pos, end: Pos, use_slopes: bool) -> Graph {
    let mut junctions = vec![start, end];
    for row in 0..grid.len() {
        for col in 0..grid[0].len() {
            let pos = (row as i64, col as i64);
            if grid[row][col] != b'#' && neighbours(grid, pos, false).len() > 2 {
                junctions.push(pos);
            }
        }
    }

    let ids: HashMap<Pos, usize> = junctions.iter().enumerate().map(|(i, pos)| (*pos, i)).collect();

    let mut graph = vec![vec![]; junctions.len()];
    for (i, junction) in junctions.iter().enumerate() {
        for first in neighbours(grid, *junction, use_slopes) {
            let (mut previous, mut pos, mut length) = (*junction, first, 1);
            let mut blocked = false;
            while !ids.contains_key(&pos) {
                let options: Vec<Pos> = neighbours(grid, pos, use_slopes).into_iter().filter(|option| *option != previous).collect();
                if options.is_empty() {
                    blocked = true; // A slope going against us
                    break;
                }
                previous = pos;
                pos = options[0];
                length += 1;
            }
            if !blocked {
                graph[i].push((ids[&pos], length));
            }
        }
    }
    graph
}

fn search(graph: &Graph, pos: usize, visited: &mut Vec<bool>) -> Option<i64> {
    if pos == 1 {
        return Some(0);
    }
    let mut best = None;
    visited[pos] = true;
    for (neighbour, length) in &graph[pos] {
        if !visited[*neighbour] {
            if let Some(res) = search(graph, *neighbour, visited) {
                best = best.max(Some(res + length));
            }
        }
    }
    visited[pos] = false;
    best
}

fn longest_hike(graph: &Graph) -> i64 {
    search(graph, 0, &mut vec![false; graph.len()]).unwrap()
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let text = std::fs::read_to_string(path).unwrap();
    let file_content: Vec<&[u8]> = text.lines().map(|line| line.as_bytes()).collect();

    let last = file_content.len() - 1;
    let start = (0, file_content[0].iter().position(|c| *c == b'.').unwrap() as i64);
    let end = (last as i64, file_content[last].iter().position(|c| *c == b'.').unwrap() as i64);

    println!("Part 1 res: {}", longest_hike(&build_graph(&file_content, start, end, true)));
    println!("Part 2 res: {}", longest_hike(&build_graph(&file_content, start, end, false)));
}
