fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();

    let mut part1_res = 0;
    let mut part2_res = 0;

    for line in file_content.lines() {
        let nums: Vec<i64> = line.split(' ').map(|val| val.parse().unwrap()).collect();
        let mut sequences = vec![nums];
        while !sequences[sequences.len() - 1].iter().all(|num| *num == 0) {
            let curr = sequences[sequences.len() - 1].windows(2).map(|pair| pair[1] - pair[0]).collect();
            sequences.push(curr);
        }

        // Extrapolating forwards and backwards, from the bottom row to the top one
        let mut forwards = 0;
        let mut backwards = 0;
        for sequence in sequences.iter().rev().skip(1) {
            forwards = sequence[sequence.len() - 1] + forwards;
            backwards = sequence[0] - backwards;
        }
        part1_res += forwards;
        part2_res += backwards;
    }

    println!("Part 1 res: {}", part1_res);
    println!("Part 2 res: {}", part2_res);
}
