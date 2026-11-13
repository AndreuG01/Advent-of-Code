use std::collections::{BTreeMap, BTreeSet, HashMap};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Gate = (String, String, String); // input a, operation, input b
type Gates = BTreeMap<String, Gate>;

fn operation(op: &str, a: i64, b: i64) -> i64 {
    match op {
        "AND" => a & b,
        "OR" => a | b,
        _ => a ^ b,
    }
}

fn value(wire: &str, wires: &mut BTreeMap<String, i64>, gates: &Gates) -> i64 {
    // There are no loops, so a wire's value can be worked out by first working
    // out the inputs of the gate that drives it
    if let Some(&known) = wires.get(wire) {
        return known;
    }
    let (a, op, b) = &gates[wire];
    let (value_a, value_b) = (value(a, wires, gates), value(b, wires, gates));
    let res = operation(op, value_a, value_b);
    wires.insert(wire.to_string(), res);
    res
}

fn is_input(wire: &str) -> bool {
    wire.starts_with('x') || wire.starts_with('y')
}

fn first_bit(a: &str, b: &str) -> bool {
    (a == "x00" && b == "y00") || (a == "y00" && b == "x00")
}

fn find_suspects(gates: &Gates, last_z: &str) -> BTreeSet<String> {
    // wire -> operations of the gates that read it
    let mut readers: HashMap<&str, BTreeSet<&str>> = HashMap::new();
    for (a, op, b) in gates.values() {
        readers.entry(a).or_default().insert(op);
        readers.entry(b).or_default().insert(op);
    }
    let no_readers = BTreeSet::new();

    let mut suspects = BTreeSet::new();
    for (out, (a, op, b)) in gates {
        let is_z = out.starts_with('z');
        let read_by = readers.get(out.as_str()).unwrap_or(&no_readers);
        // Every output bit is an XOR except the last one, which is the final carry
        let bad_z = is_z && out != last_z && op != "XOR";
        let bad_last_z = out == last_z && op != "OR";
        // An XOR of two internal wires can only be the one producing a z bit
        let bad_xor = op == "XOR" && !is_input(a) && !is_z;
        // The partial sum of x_i and y_i has to go into the XOR of the next level
        let bad_partial = op == "XOR" && is_input(a) && !first_bit(a, b) && !read_by.contains("XOR");
        // Both carry halves are only combined by an OR (except bit 0, whose
        // carry goes straight into bit 1)
        let bad_carry = op == "AND" && !first_bit(a, b) && (read_by.len() != 1 || !read_by.contains("OR"));
        if bad_z || bad_last_z || bad_xor || bad_partial || bad_carry {
            suspects.insert(out.clone());
        }
    }
    suspects
}

// A bad swap can create a loop, which a correct adder never has
fn evaluate(gates: &Gates, values: &mut HashMap<String, i64>, wire: &str, depth: usize) -> Option<i64> {
    if let Some(&known) = values.get(wire) {
        return Some(known);
    }
    if depth > gates.len() {
        return None;
    }
    let (a, op, b) = &gates[wire];
    let value_a = evaluate(gates, values, a, depth + 1)?;
    let value_b = evaluate(gates, values, b, depth + 1)?;
    let res = operation(op, value_a, value_b);
    values.insert(wire.to_string(), res);
    Some(res)
}

fn add(gates: &Gates, num_bits: usize, x: i64, y: i64) -> Option<i64> {
    let mut values = HashMap::new();
    for i in 0..num_bits {
        values.insert(format!("x{:02}", i), x >> i & 1);
        values.insert(format!("y{:02}", i), y >> i & 1);
    }
    let mut total = 0;
    for i in 0..=num_bits {
        total |= evaluate(gates, &mut values, &format!("z{:02}", i), 0)? << i;
    }
    Some(total)
}

fn adds_correctly(gates: &Gates, num_bits: usize) -> bool {
    // A small generator, as any random numbers will do
    let mut state: u64 = 1;
    let mut random = || {
        state = state.wrapping_mul(6364136223846793005).wrapping_add(1442695040888963407);
        (state >> 16) as i64
    };
    let limit = (1i64 << num_bits) - 1;
    let mut tests = vec![(limit, 1), (limit, limit), (0, 0)];
    for _ in 0..30 {
        let (x, y) = (random() & limit, random() & limit);
        tests.push((x, y));
    }
    tests.iter().all(|&(x, y)| add(gates, num_bits, x, y) == Some(x + y))
}

// Tries every way of splitting the wires into pairs, swapping them on top of the circuit
fn some_pairing_works(items: &[String], swapped: &Gates, num_bits: usize) -> bool {
    if items.is_empty() {
        return adds_correctly(swapped, num_bits);
    }
    let first = &items[0];
    let rest = &items[1..];
    for (i, other) in rest.iter().enumerate() {
        let mut remaining = rest.to_vec();
        remaining.remove(i);
        let mut next = swapped.clone();
        next.insert(first.clone(), swapped[other].clone());
        next.insert(other.clone(), swapped[first].clone());
        if some_pairing_works(&remaining, &next, num_bits) {
            return true;
        }
    }
    false
}

fn main() {
    let file_content = read_text();
    let (values_section, gates_section) = file_content.split_once("\n\n").unwrap();

    let mut wires = BTreeMap::new();
    for line in values_section.lines() {
        let (name, wire_value) = line.split_once(": ").unwrap();
        wires.insert(name.to_string(), wire_value.parse::<i64>().unwrap());
    }

    // output wire -> (input a, operation, input b)
    let mut gates: Gates = BTreeMap::new();
    for line in gates_section.lines() {
        let parts: Vec<&str> = line.split(' ').collect();
        gates.insert(parts[4].to_string(), (parts[0].to_string(), parts[1].to_string(), parts[2].to_string()));
    }

    // z00 is the least significant bit
    let z_wires: Vec<&String> = gates.keys().filter(|wire| wire.starts_with('z')).collect();
    let mut part_1_res: i64 = 0;
    for wire in &z_wires {
        let bit: u32 = wire[1..].parse().unwrap();
        part_1_res |= value(wire, &mut wires, &gates) << bit;
    }
    println!("Part 1 res: {}", part_1_res);

    // Part 2: the circuit should be a ripple-carry adder, where every bit i > 0
    // is built from the same five gates:
    //   x_i XOR y_i -> partial          x_i AND y_i -> direct carry
    //   partial XOR carry_in -> z_i     partial AND carry_in -> chained carry
    //   direct carry OR chained carry -> carry_out
    // A swapped output wire breaks that pattern, so look for gates whose output
    // isn't used the way its type requires.
    let num_bits = wires.keys().filter(|wire| wire.starts_with('x')).count();
    let last_z = format!("z{:02}", num_bits);

    // An adder has one output bit per input bit plus the final carry; the
    // examples don't, so there's nothing to fix in them
    if z_wires.len() != num_bits + 1 {
        println!("Part 2: this circuit isn't an adder");
        return;
    }

    let suspects: Vec<String> = find_suspects(&gates, &last_z).into_iter().collect();

    // Double check the suspects by finding the swaps that make it add correctly
    if some_pairing_works(&suspects, &gates, num_bits) {
        println!("Part 2 res: {}", suspects.join(","));
    } else {
        println!("Part 2: no pairing of the suspicious wires makes the circuit add correctly");
    }
}
