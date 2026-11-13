fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn grove_coordinates(numbers: &[i64], key: i64, rounds: i32) -> i64 {
    let n = numbers.len();
    // Numbers repeat, so what moves around are their original positions
    let mut order: Vec<usize> = (0..n).collect();

    for _ in 0..rounds {
        for i in 0..n {
            let position = order.iter().position(|elem| *elem == i).unwrap();
            order.remove(position);
            let target = (position as i64 + numbers[i] * key).rem_euclid(n as i64 - 1);
            order.insert(target as usize, i);
        }
    }

    let zero = numbers.iter().position(|number| *number == 0).unwrap();
    let zero_position = order.iter().position(|elem| *elem == zero).unwrap();
    [1000, 2000, 3000].iter().map(|offset| numbers[order[(zero_position + offset) % n]] * key).sum()
}

fn main() {
    let file_content = read_text();

    let numbers: Vec<i64> = file_content.lines().map(|line| line.parse().unwrap()).collect();

    let part_1_res = grove_coordinates(&numbers, 1, 1);
    let part_2_res = grove_coordinates(&numbers, 811589153, 10);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
