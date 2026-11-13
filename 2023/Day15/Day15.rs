fn get_hash(input: &str) -> usize {
    let mut res = 0;
    for character in input.bytes() {
        res += character as usize;
        res *= 17;
        res %= 256;
    }
    res
}

fn part_1(input: &[&str]) -> usize {
    input.iter().map(|string| get_hash(string)).sum()
}

fn part_2(input: &[&str]) -> usize {
    let mut boxes: Vec<Vec<(&str, usize)>> = vec![vec![]; 256];

    for string in input {
        if let Some((box_str, focal_length)) = string.split_once('=') {
            let focal_length = focal_length.parse().unwrap();
            let curr_box = &mut boxes[get_hash(box_str)];
            match curr_box.iter_mut().find(|elem| elem.0 == box_str) {
                Some(elem) => elem.1 = focal_length,
                None => curr_box.push((box_str, focal_length)),
            }
        } else {
            let box_str = string.split('-').next().unwrap();
            boxes[get_hash(box_str)].retain(|elem| elem.0 != box_str);
        }
    }

    let mut res = 0;
    for (key, val) in boxes.iter().enumerate() {
        for (pos, elem) in val.iter().enumerate() {
            res += (key + 1) * (pos + 1) * elem.1;
        }
    }
    res
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();
    let strings: Vec<&str> = file_content.trim().split(',').collect();

    println!("Part 1 res: {}", part_1(&strings));
    println!("Part 2 res: {}", part_2(&strings));
}
