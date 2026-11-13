fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const GROUP_LENGTH: usize = 5;

struct Transmission {
    bits: Vec<u8>,
    position: usize,
    version_sum: u64,
}

impl Transmission {
    fn read_bits(&mut self, amount: usize) -> u64 {
        let mut value = 0;
        for _ in 0..amount {
            value = value * 2 + self.bits[self.position] as u64;
            self.position += 1;
        }
        value
    }

    fn read_literal(&mut self) -> u64 {
        let mut value = 0;
        let mut last_group = false;
        while !last_group {
            last_group = self.read_bits(1) == 0;
            value = value * 16 + self.read_bits(GROUP_LENGTH - 1);
        }
        value
    }

    // Reads the packet at position, adding its version to version_sum, and returns its value
    fn read_packet(&mut self) -> u64 {
        self.version_sum += self.read_bits(3);
        let id = self.read_bits(3);
        if id == 4 {
            return self.read_literal();
        }

        let mut values = vec![];
        if self.read_bits(1) == 0 {
            let length_subpackets = self.read_bits(15) as usize;
            let end = self.position + length_subpackets;
            while self.position < end {
                values.push(self.read_packet());
            }
        } else {
            for _ in 0..self.read_bits(11) {
                values.push(self.read_packet());
            }
        }
        apply_operation(id, &values)
    }
}

fn apply_operation(id: u64, values: &[u64]) -> u64 {
    match id {
        0 => values.iter().sum(),
        1 => values.iter().product(),
        2 => *values.iter().min().unwrap(),
        3 => *values.iter().max().unwrap(),
        5 => (values[0] > values[1]) as u64,
        6 => (values[0] < values[1]) as u64,
        _ => (values[0] == values[1]) as u64,
    }
}

fn main() {
    let file_content = read_text();

    let mut bits = vec![];
    for c in file_content.chars() {
        let value = c.to_digit(16).unwrap();
        for bit in (0..4).rev() {
            bits.push(((value >> bit) & 1) as u8);
        }
    }

    let mut transmission = Transmission { bits, position: 0, version_sum: 0 };
    let part_2_res = transmission.read_packet();
    let part_1_res = transmission.version_sum;

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
