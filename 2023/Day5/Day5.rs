type Mapping = (i64, i64, i64); // destination start, source start, length

fn seed_location(mut seed: i64, maps: &[Vec<Mapping>]) -> i64 {
    for curr_map in maps {
        for (destination, source, length) in curr_map {
            if *source <= seed && seed < source + length {
                seed += destination - source;
                break;
            }
        }
    }
    seed
}

// Cut every [start, end) range into the pieces each mapping moves. Whatever no
// mapping touches stays where it is
fn map_ranges(mut ranges: Vec<(i64, i64)>, curr_map: &[Mapping]) -> Vec<(i64, i64)> {
    let mut moved = vec![];
    for (destination, source, length) in curr_map {
        let mut remaining = vec![];
        for (start, end) in ranges {
            let overlap_start = start.max(*source);
            let overlap_end = end.min(source + length);
            if overlap_start >= overlap_end {
                remaining.push((start, end));
                continue;
            }
            moved.push((overlap_start + destination - source, overlap_end + destination - source));
            if start < overlap_start {
                remaining.push((start, overlap_start));
            }
            if overlap_end < end {
                remaining.push((overlap_end, end));
            }
        }
        ranges = remaining;
    }
    moved.extend(ranges);
    moved
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();
    let blocks: Vec<&str> = file_content.trim().split("\n\n").collect();

    let seeds: Vec<i64> = blocks[0].split(": ").nth(1).unwrap().split(' ').map(|num| num.parse().unwrap()).collect();

    let mut maps: Vec<Vec<Mapping>> = vec![];
    for block in &blocks[1..] {
        let mut curr_map = vec![];
        for line in block.lines().skip(1) {
            let nums: Vec<i64> = line.split(' ').map(|num| num.parse().unwrap()).collect();
            curr_map.push((nums[0], nums[1], nums[2]));
        }
        maps.push(curr_map);
    }

    let part_1_res = seeds.iter().map(|seed| seed_location(*seed, &maps)).min().unwrap();

    // Part 2: the seeds line is made of (start, length) pairs
    let mut ranges: Vec<(i64, i64)> = seeds.chunks(2).map(|pair| (pair[0], pair[0] + pair[1])).collect();
    for curr_map in &maps {
        ranges = map_ranges(ranges, curr_map);
    }

    let part_2_res = ranges.iter().map(|range| range.0).min().unwrap();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
