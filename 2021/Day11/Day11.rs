fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const SIZE_MATRIX: i32 = 10;

type Values = Vec<Vec<u32>>;
type Flashed = Vec<Vec<bool>>;

fn flash(values: &mut Values, flashed: &mut Flashed, row: i32, column: i32, mut flashes: i32) -> i32 {
    if row >= 0 && row < SIZE_MATRIX && column >= 0 && column < SIZE_MATRIX {
        let (r, c) = (row as usize, column as usize);
        values[r][c] += 1;
        if flashed[r][c] {
            values[r][c] = 0;
            return flashes;
        }
        if values[r][c] > 9 {
            flashed[r][c] = true;
            flashes += 1;
            for i in [row + 1, row - 1, row] {
                for j in [column, column + 1, column - 1] {
                    if i != row || j != column {
                        flashes = flash(values, flashed, i, j, flashes);
                    }
                }
            }
            values[r][c] = 0;
        }
    }
    flashes
}

fn step(values: &mut Values) -> i32 {
    let size = SIZE_MATRIX as usize;
    let mut flashed = vec![vec![false; size]; size];
    let mut flashes = 0;
    // First, we increase the energy value by 1
    for value in values.iter_mut().flatten() {
        *value += 1;
    }
    // We look for flashed octopus
    for row in 0..size {
        for column in 0..size {
            if values[row][column] > 9 {
                flashes += flash(values, &mut flashed, row as i32, column as i32, 0);
            }
        }
    }
    flashes
}

fn main() {
    let file_content = read_text();

    let mut values: Values = file_content.lines().map(|line| line.chars().map(|c| c.to_digit(10).unwrap()).collect()).collect();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    // All the octopuses are at 0 when they flash at the same time
    while values.iter().flatten().any(|value| *value != 0) {
        let flashes = step(&mut values);
        part_2_res += 1;
        if part_2_res <= 100 {
            part_1_res += flashes;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
