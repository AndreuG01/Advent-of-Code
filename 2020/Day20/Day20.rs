use std::collections::{BTreeMap, HashMap, HashSet};
use std::env;
use std::fs;

type Tile = Vec<Vec<u8>>;

// Top, right, bottom and left
fn borders(tile: &Tile) -> [Vec<u8>; 4] {
    [
        tile[0].clone(),
        tile.iter().map(|row| row[row.len() - 1]).collect(),
        tile[tile.len() - 1].clone(),
        tile.iter().map(|row| row[0]).collect(),
    ]
}

// A flipped tile has its border reversed, so both ways count as the same border
fn canonical(border: &[u8]) -> Vec<u8> {
    let reversed: Vec<u8> = border.iter().rev().copied().collect();
    if reversed.as_slice() < border { reversed } else { border.to_vec() }
}

fn rotate(tile: &Tile) -> Tile {
    (0..tile[0].len())
        .map(|col| tile.iter().rev().map(|row| row[col]).collect())
        .collect()
}

// The four rotations of the tile, and the same flipped
fn orientations(tile: &Tile) -> Vec<Tile> {
    let mut res = Vec::new();
    let mut current = tile.clone();
    for _ in 0..4 {
        current = rotate(&current);
        res.push(current.clone());
        res.push(current.iter().map(|row| row.iter().rev().copied().collect()).collect());
    }
    res
}

struct Puzzle {
    tiles: BTreeMap<i64, Tile>,
    tiles_with: HashMap<Vec<u8>, Vec<i64>>, // the IDs of the tiles that have each border
}

impl Puzzle {
    fn is_outer(&self, border: &[u8]) -> bool {
        self.tiles_with[&canonical(border)].len() == 1
    }

    // The other tile with that border, turned so its side (0 top, 3 left) is that border
    fn neighbour(&self, tile_id: i64, border: &[u8], side: usize) -> (i64, Tile) {
        let other = *self.tiles_with[&canonical(border)].iter().find(|&&other| other != tile_id).unwrap();
        let tile = orientations(&self.tiles[&other])
            .into_iter()
            .find(|tile| borders(tile)[side] == border)
            .unwrap();
        (other, tile)
    }
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();

    let mut puzzle = Puzzle { tiles: BTreeMap::new(), tiles_with: HashMap::new() };
    for block in file_content.trim().split("\n\n") {
        let lines: Vec<&str> = block.lines().collect();
        let tile_id: i64 = lines[0][5..lines[0].len() - 1].parse().unwrap(); // e.g. "Tile 2311:"
        puzzle.tiles.insert(tile_id, lines[1..].iter().map(|line| line.as_bytes().to_vec()).collect());
    }

    for (&tile_id, tile) in &puzzle.tiles {
        for border in borders(tile) {
            puzzle.tiles_with.entry(canonical(&border)).or_default().push(tile_id);
        }
    }

    // The corners are the tiles with two borders that match nothing
    let mut part_1_res = 1;
    let mut corners = Vec::new();
    for (&tile_id, tile) in &puzzle.tiles {
        if borders(tile).iter().filter(|border| puzzle.is_outer(border)).count() == 2 {
            corners.push(tile_id);
            part_1_res *= tile_id;
        }
    }

    // Part 2: start at a corner turned to be the top left one, and go on from there
    let size = (puzzle.tiles.len() as f64).sqrt().round() as usize;
    let mut first_id = corners[0];
    let mut first_tile = orientations(&puzzle.tiles[&first_id])
        .into_iter()
        .find(|tile| puzzle.is_outer(&borders(tile)[0]) && puzzle.is_outer(&borders(tile)[3]))
        .unwrap();

    let mut image: Tile = Vec::new();
    for tile_row in 0..size {
        let mut row_tiles = vec![(first_id, first_tile.clone())];
        for _ in 0..size - 1 {
            let (tile_id, tile) = &row_tiles[row_tiles.len() - 1];
            let next = puzzle.neighbour(*tile_id, &borders(tile)[1], 3);
            row_tiles.push(next);
        }
        if tile_row < size - 1 {
            (first_id, first_tile) = puzzle.neighbour(first_id, &borders(&first_tile)[2], 0);
        }

        // Without the borders of the tiles
        for line in 1..first_tile.len() - 1 {
            let mut image_line = Vec::new();
            for (_, tile) in &row_tiles {
                image_line.extend(&tile[line][1..tile[line].len() - 1]);
            }
            image.push(image_line);
        }
    }

    let monster = [
        "                  # ",
        "#    ##    ##    ###",
        " #  #  #  #  #  #   ",
    ];
    let mut monster_cells = Vec::new();
    for (r, line) in monster.iter().enumerate() {
        for (c, char) in line.chars().enumerate() {
            if char == '#' {
                monster_cells.push((r, c));
            }
        }
    }

    // Only one orientation of the image has monsters
    let mut part_2_res = 0;
    for picture in orientations(&image) {
        let mut found = HashSet::new();
        for row in 0..=picture.len() - monster.len() {
            for col in 0..=picture[0].len() - monster[0].len() {
                if monster_cells.iter().all(|&(r, c)| picture[row + r][col + c] == b'#') {
                    found.extend(monster_cells.iter().map(|&(r, c)| (row + r, col + c)));
                }
            }
        }
        if !found.is_empty() {
            let total = picture.iter().flatten().filter(|&&cell| cell == b'#').count();
            part_2_res = total - found.len();
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
