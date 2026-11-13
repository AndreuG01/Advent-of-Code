fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Every integer in the text, with its sign
fn find_numbers(text: &str) -> Vec<i64> {
    let chars: Vec<char> = text.chars().collect();
    let mut numbers = vec![];
    let mut i = 0;
    while i < chars.len() {
        let negative = chars[i] == '-' && i + 1 < chars.len() && chars[i + 1].is_ascii_digit();
        if negative || chars[i].is_ascii_digit() {
            let start = i;
            i += 1;
            while i < chars.len() && chars[i].is_ascii_digit() {
                i += 1;
            }
            numbers.push(chars[start..i].iter().collect::<String>().parse().unwrap());
        } else {
            i += 1;
        }
    }
    numbers
}

type Matrix = Vec<Vec<i32>>;

const FONT: [(&str, char); 16] = [
    (".##.#..##..######..##..#", 'A'), ("###.#..####.#..##..####.", 'B'), (".##.#..##...#...#..#.##.", 'C'),
    ("#####...###.#...#...####", 'E'), ("#####...###.#...#...#...", 'F'), (".##.#..##...#.###..#.###", 'G'),
    ("#..##..######..##..##..#", 'H'), ("..##...#...#...##..#.##.", 'J'), ("#..##.#.##..#.#.#.#.#..#", 'K'),
    ("#...#...#...#...#...####", 'L'), (".##.#..##..##..##..#.##.", 'O'), ("###.#..##..####.#...#...", 'P'),
    ("###.#..##..####.#.#.#..#", 'R'), (".####...#....##....####.", 'S'), ("#..##..##..##..##..#.##.", 'U'),
    ("####...#..#..#..#...####", 'Z'),
];

fn fold_matrix(matrix: &mut Matrix, axis: char, fold_coordinate: usize) {
    let biggest_row = matrix.len();
    let biggest_column = matrix[0].len();
    if axis == 'y' {
        // Horizontal fold
        let mut corresponding_row = fold_coordinate - 1;
        for row in fold_coordinate + 1..biggest_row {
            for column in 0..biggest_column {
                if matrix[row][column] == 1 {
                    matrix[corresponding_row][column] = 1;
                }
            }
            corresponding_row = corresponding_row.wrapping_sub(1);
        }
        for row in fold_coordinate..biggest_row {
            matrix[row] = vec![0; biggest_column];
        }
    } else {
        // Vertical fold
        for row in 0..biggest_row {
            let mut corresponding_column = fold_coordinate - 1;
            for column in fold_coordinate + 1..biggest_column {
                if matrix[row][column] == 1 {
                    matrix[row][corresponding_column] = 1;
                }
                corresponding_column = corresponding_column.wrapping_sub(1);
            }
            for column in fold_coordinate..biggest_column {
                matrix[row][column] = 0;
            }
        }
    }
}

// The folded paper shows letters 4 wide and 6 tall, with 1 empty column between them
fn read_letters(matrix: &Matrix) -> String {
    let mut letters = String::new();
    let mut start = 0;
    while start + 4 <= matrix[0].len() {
        let mut shape = String::new();
        for row in 0..6 {
            for column in start..start + 4 {
                shape.push(if matrix[row][column] == 1 { '#' } else { '.' });
            }
        }
        if shape.contains('#') {
            letters.push(FONT.iter().find(|font| font.0 == shape).map_or('?', |font| font.1));
        }
        start += 5;
    }
    letters
}

fn main() {
    let file_content = read_text();

    // A white line separates the coordinates and the fold instructions
    let (points, folds) = file_content.split_once("\n\n").unwrap();
    let all_points: Vec<Vec<i64>> = points.lines().map(find_numbers).collect();

    let biggest_column = all_points.iter().map(|point| point[0]).max().unwrap() as usize;
    let biggest_row = all_points.iter().map(|point| point[1]).max().unwrap() as usize;

    let mut matrix = vec![vec![0; biggest_column + 1]; biggest_row + 1];
    for point in &all_points {
        matrix[point[1] as usize][point[0] as usize] = 1;
    }

    let mut part_1_res = 0;
    for (i, line) in folds.lines().enumerate() {
        let (axis, value) = line.split(' ').last().unwrap().split_once('=').unwrap();
        fold_matrix(&mut matrix, axis.chars().next().unwrap(), value.parse().unwrap());
        if i == 0 {
            part_1_res = matrix.iter().flatten().sum();
        }
    }

    let part_2_res = read_letters(&matrix);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
