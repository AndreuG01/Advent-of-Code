fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Returns (position after the node, sum of its metadata, value of the node)
fn read_node(numbers: &[usize], mut pos: usize) -> (usize, usize, usize) {
    let (num_children, num_metadata) = (numbers[pos], numbers[pos + 1]);
    pos += 2;

    let mut metadata_sum = 0;
    let mut child_values = vec![];
    for _ in 0..num_children {
        let (next, child_sum, child_value) = read_node(numbers, pos);
        pos = next;
        metadata_sum += child_sum;
        child_values.push(child_value);
    }

    let metadata = &numbers[pos..pos + num_metadata];
    metadata_sum += metadata.iter().sum::<usize>();

    let value = if num_children == 0 {
        metadata.iter().sum()
    } else {
        // Metadata entries are 1-based indexes; the ones out of range count as 0
        metadata.iter().filter(|&&m| 1 <= m && m <= num_children).map(|&m| child_values[m - 1]).sum()
    };

    (pos + num_metadata, metadata_sum, value)
}

fn main() {
    let file_content = read_text();
    let numbers: Vec<usize> = file_content.split(' ').map(|number| number.parse().unwrap()).collect();

    let (_, part_1_res, part_2_res) = read_node(&numbers, 0);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
