fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Each element is (number, visited)
type Bingo = Vec<Vec<(i32, bool)>>;

fn read_bingos(file_content: &str) -> Vec<Bingo> {
    let numbers: Vec<i32> = file_content.lines().skip(1).flat_map(|line| line.split_whitespace()).map(|num| num.parse().unwrap()).collect();
    numbers
        .chunks(25)
        .map(|chunk| chunk.chunks(5).map(|row| row.iter().map(|num| (*num, false)).collect()).collect())
        .collect()
}

fn bingo_wins(bingo: &Bingo) -> bool {
    (0..5).any(|i| (0..5).all(|j| bingo[i][j].1) || (0..5).all(|j| bingo[j][i].1))
}

fn get_winning_bingo(bingos: &[Bingo]) -> Option<usize> {
    bingos.iter().position(bingo_wins)
}

fn mark_number_visited(bingos: &mut [Bingo], number: i32) {
    for element in bingos.iter_mut().flatten().flatten() {
        if element.0 == number {
            element.1 = true;
        }
    }
}

fn get_score_bingo(bingo: &Bingo, last_num_called: i32) -> i32 {
    bingo.iter().flatten().filter(|element| !element.1).map(|element| element.0).sum::<i32>() * last_num_called
}

fn main() {
    let file_content = read_text();

    let int_numbers: Vec<i32> = file_content.lines().next().unwrap().split(',').map(|num| num.parse().unwrap()).collect();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    // Part 1: the first bingo to win
    let mut all_bingos = read_bingos(&file_content);
    for number in &int_numbers {
        mark_number_visited(&mut all_bingos, *number);
        if let Some(winning_bingo) = get_winning_bingo(&all_bingos) {
            part_1_res = get_score_bingo(&all_bingos[winning_bingo], *number);
            break;
        }
    }

    // Part 2: the last bingo to win
    let mut all_bingos = read_bingos(&file_content);
    for number in &int_numbers {
        mark_number_visited(&mut all_bingos, *number);
        let mut winning_bingo = get_winning_bingo(&all_bingos);
        // More than one bingo can win at the same time, so all the winning ones have to go
        while winning_bingo.is_some() && all_bingos.len() != 1 {
            all_bingos.remove(winning_bingo.unwrap());
            winning_bingo = get_winning_bingo(&all_bingos);
        }
        if let (Some(last), 1) = (winning_bingo, all_bingos.len()) {
            part_2_res = get_score_bingo(&all_bingos[last], *number);
            break;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
