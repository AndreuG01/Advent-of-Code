fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const FONT: [(&str, char); 18] = [
    (".##.#..##..######..##..#", 'A'), ("###.#..####.#..##..####.", 'B'), (".##.#..##...#...#..#.##.", 'C'),
    ("#####...###.#...#...####", 'E'), ("#####...###.#...#...#...", 'F'), (".##.#..##...#.###..#.###", 'G'),
    ("#..##..######..##..##..#", 'H'), (".###..#...#...#...#..###", 'I'), ("..##...#...#...##..#.##.", 'J'),
    ("#..##.#.##..#.#.#.#.#..#", 'K'), ("#...#...#...#...#...####", 'L'), (".##.#..##..##..##..#.##.", 'O'),
    ("###.#..##..####.#...#...", 'P'), ("###.#..##..####.#.#.#..#", 'R'), (".####...#....##....####.", 'S'),
    ("#..##..##..##..##..#.##.", 'U'), ("#...#....#.#..#...#...#.", 'Y'), ("####...#..#..#..#...####", 'Z'),
];

fn read_letters(image: &[Vec<char>]) -> String {
    // Letters are 4 wide and 6 tall, with 1 empty column between them
    let mut letters = String::new();
    for start in (0..image[0].len()).step_by(5) {
        let mut shape = String::new();
        for row in image {
            for column in start..start + 4 {
                shape.push(*row.get(column).unwrap_or(&'.'));
            }
        }
        if shape.contains('#') {
            letters.push(FONT.iter().find(|(key, _)| *key == shape).map_or('?', |(_, letter)| *letter));
        }
    }
    letters
}

fn main() {
    let file_content = read_text();
    let digits: Vec<char> = file_content.chars().collect();

    // The example image is 2x2, the real one 25x6
    let (width, height) = if digits.len() >= 150 { (25, 6) } else { (2, 2) };
    let layers: Vec<&[char]> = digits.chunks(width * height).collect();

    let count = |layer: &[char], digit: char| layer.iter().filter(|&&value| value == digit).count();
    let mut fewest_zeros = layers[0];
    for layer in &layers {
        if count(layer, '0') < count(fewest_zeros, '0') {
            fewest_zeros = layer;
        }
    }
    let part_1_res = count(fewest_zeros, '1') * count(fewest_zeros, '2');

    // The first layer that isn't transparent (2) gives the colour of each pixel
    let mut pixels = vec![];
    for i in 0..width * height {
        let colour = layers.iter().map(|layer| layer[i]).find(|&value| value != '2').unwrap();
        pixels.push(if colour == '1' { '#' } else { '.' });
    }
    let image: Vec<Vec<char>> = pixels.chunks(width).map(|row| row.to_vec()).collect();
    let part_2_res = if height == 6 { read_letters(&image) } else { "0".to_string() };

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
