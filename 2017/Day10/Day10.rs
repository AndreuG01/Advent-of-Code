fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn knot_round(marks: &mut Vec<usize>, lengths: &[usize], position: &mut usize, skip: &mut usize) {
    let size = marks.len();
    for &length in lengths {
        for i in 0..length / 2 {
            marks.swap((*position + i) % size, (*position + length - 1 - i) % size);
        }
        *position = (*position + length + *skip) % size;
        *skip += 1;
    }
}

fn knot_hash(text: &str) -> String {
    let mut lengths: Vec<usize> = text.bytes().map(|byte| byte as usize).collect();
    lengths.extend([17, 31, 73, 47, 23]);

    let mut marks: Vec<usize> = (0..256).collect();
    let (mut position, mut skip) = (0, 0);
    for _ in 0..64 {
        knot_round(&mut marks, &lengths, &mut position, &mut skip);
    }

    let mut hash_text = String::new();
    for block in marks.chunks(16) {
        let dense = block.iter().fold(0, |value, mark| value ^ mark);
        hash_text += &format!("{:02x}", dense);
    }
    hash_text
}

fn main() {
    let file_content = read_text();

    // The example uses a list of 5 marks instead of 256
    let size = if input_path().contains("example") { 5 } else { 256 };

    let mut marks: Vec<usize> = (0..size).collect();
    let lengths: Vec<usize> = file_content.split(',').map(|value| value.parse().unwrap()).collect();
    knot_round(&mut marks, &lengths, &mut 0, &mut 0);

    let part_1_res = marks[0] * marks[1];
    let part_2_res = knot_hash(&file_content);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
