fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn count_lit(image: &[Vec<bool>]) -> usize {
    image.iter().flatten().filter(|pixel| **pixel).count()
}

fn main() {
    let file_content = read_text();

    // The algorithm can be split over several lines, up to the first empty line
    let (algorithm_lines, image_lines) = file_content.split_once("\n\n").unwrap();
    let algorithm: Vec<char> = algorithm_lines.chars().filter(|c| *c != '\n').collect();
    let mut image: Vec<Vec<bool>> = image_lines.lines().map(|line| line.chars().map(|c| c == '#').collect()).collect();

    // The infinite outside is all the same pixel, but it can change on every step
    let mut outside = false;
    let mut part_1_res = 0;

    for step in 0..50 {
        let rows = image.len() as i32;
        let columns = image[0].len() as i32;
        let mut enhanced = vec![vec![false; columns as usize + 2]; rows as usize + 2];
        for i in 0..rows + 2 {
            for j in 0..columns + 2 {
                let mut index = 0;
                for row in i - 2..=i {
                    for column in j - 2..=j {
                        let inside = row >= 0 && row < rows && column >= 0 && column < columns;
                        let pixel = if inside { image[row as usize][column as usize] } else { outside };
                        index = index * 2 + pixel as usize;
                    }
                }
                enhanced[i as usize][j as usize] = algorithm[index] == '#';
            }
        }
        outside = algorithm[if outside { 511 } else { 0 }] == '#';
        image = enhanced;
        if step == 1 {
            part_1_res = count_lit(&image);
        }
    }

    let part_2_res = count_lit(&image);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
