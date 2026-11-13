// Dynamic programming: ways[pos][group] = ways to place combinations[group..] in arrangement[pos..]
fn count_arrangements(arrangement: &[u8], combinations: &[usize]) -> u64 {
    let length = arrangement.len();
    let groups = combinations.len();
    let mut ways = vec![vec![0u64; groups + 1]; length + 2];
    ways[length][groups] = 1;
    ways[length + 1][groups] = 1;

    for pos in (0..length).rev() {
        for group in (0..=groups).rev() {
            let mut res = 0;
            if arrangement[pos] != b'#' {
                res += ways[pos + 1][group]; // This spring can be operational
            }

            if arrangement[pos] != b'.' && group < groups {
                // A group can start here
                let end = pos + combinations[group];
                let fits = end <= length && !arrangement[pos..end].contains(&b'.');
                if fits && (end == length || arrangement[end] != b'#') {
                    res += ways[end + 1][group + 1]; // One operational spring after the group
                }
            }
            ways[pos][group] = res;
        }
    }
    ways[0][0]
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();

    let mut part1_res = 0;
    let mut part2_res = 0;

    for line in file_content.lines() {
        let (arrangement, groups) = line.split_once(' ').unwrap();
        let combinations: Vec<usize> = groups.split(',').map(|num| num.parse().unwrap()).collect();

        part1_res += count_arrangements(arrangement.as_bytes(), &combinations);

        // Part 2: five copies of the row, joined by ?
        let unfolded = vec![arrangement; 5].join("?");
        part2_res += count_arrangements(unfolded.as_bytes(), &combinations.repeat(5));
    }

    println!("Part 1 res: {}", part1_res);
    println!("Part 2 res: {}", part2_res);
}
