fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

#[derive(Clone)]
struct Cart {
    x: i32,
    y: i32,
    dx: i32,
    dy: i32,
    turns: i32,
    crashed: bool,
}

impl Cart {
    fn step(&mut self, grid: &[Vec<char>]) {
        self.x += self.dx;
        self.y += self.dy;
        let (dx, dy) = (self.dx, self.dy);
        match grid[self.y as usize][self.x as usize] {
            '/' => (self.dx, self.dy) = (-dy, -dx),
            '\\' => (self.dx, self.dy) = (dy, dx),
            '+' => {
                // Left, straight, right, and again
                if self.turns % 3 == 0 {
                    (self.dx, self.dy) = (dy, -dx);
                } else if self.turns % 3 == 2 {
                    (self.dx, self.dy) = (-dy, dx);
                }
                self.turns += 1;
            }
            _ => {}
        }
    }
}

fn main() {
    // read_text only trims the end: the spaces at the start are part of the map
    let file_content = read_text();
    let grid: Vec<Vec<char>> = file_content.lines().map(|line| line.chars().collect()).collect();

    let mut carts = vec![];
    for (y, row) in grid.iter().enumerate() {
        for (x, cell) in row.iter().enumerate() {
            let direction = match cell {
                '^' => (0, -1),
                '>' => (1, 0),
                'v' => (0, 1),
                '<' => (-1, 0),
                _ => continue,
            };
            carts.push(Cart { x: x as i32, y: y as i32, dx: direction.0, dy: direction.1, turns: 0, crashed: false });
        }
    }

    let mut first_crash = String::new();
    while carts.len() > 1 {
        // Carts move in reading order
        carts.sort_by_key(|cart| (cart.y, cart.x));
        for i in 0..carts.len() {
            if carts[i].crashed {
                continue;
            }
            carts[i].step(&grid);
            for j in 0..carts.len() {
                if i != j && !carts[j].crashed && carts[j].x == carts[i].x && carts[j].y == carts[i].y {
                    carts[i].crashed = true;
                    carts[j].crashed = true;
                    if first_crash.is_empty() {
                        first_crash = format!("{},{}", carts[i].x, carts[i].y);
                    }
                }
            }
        }
        carts.retain(|cart| !cart.crashed);
    }

    println!("Part 1 res: {}", first_crash);
    println!("Part 2 res: {},{}", carts[0].x, carts[0].y);
}
