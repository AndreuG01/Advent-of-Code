import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readText() -> String {
    let text = try! String(contentsOfFile: inputPath(), encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

struct Gate {
    let a: String
    let op: String
    let b: String
}

typealias Gates = [String: Gate]

func operation(_ op: String, _ a: Int, _ b: Int) -> Int {
    if op == "AND" { return a & b }
    if op == "OR" { return a | b }
    return a ^ b
}

let fileContent = readLines()

var wires: [String: Int] = [:]
var gates: Gates = [:]  // output wire -> (input a, operation, input b)
var readingValues = true
for line in fileContent {
    if line.isEmpty {
        readingValues = false
    } else if readingValues {
        let parts = words(line)  // "x00: 1"
        wires[String(parts[0].dropLast())] = Int(parts[1])!
    } else {
        let parts = words(line)  // "x00 AND y00 -> z00"
        gates[parts[4]] = Gate(a: parts[0], op: parts[1], b: parts[2])
    }
}

func value(_ wire: String) -> Int {
    // There are no loops, so a wire's value can be worked out by first working
    // out the inputs of the gate that drives it
    if let known = wires[wire] { return known }
    let gate = gates[wire]!
    let res = operation(gate.op, value(gate.a), value(gate.b))
    wires[wire] = res
    return res
}

// z00 is the least significant bit
let zWires = gates.keys.filter { $0.hasPrefix("z") }
var part1Res = 0
for wire in zWires {
    part1Res |= value(wire) << Int(wire.dropFirst())!
}
print("Part 1 res: \(part1Res)")

// Part 2: the circuit should be a ripple-carry adder, where every bit i > 0
// is built from the same five gates:
//   x_i XOR y_i -> partial          x_i AND y_i -> direct carry
//   partial XOR carry_in -> z_i     partial AND carry_in -> chained carry
//   direct carry OR chained carry -> carry_out
// A swapped output wire breaks that pattern, so look for gates whose output
// isn't used the way its type requires.
let numBits = wires.keys.filter { $0.hasPrefix("x") }.count

func wireName(_ prefix: String, _ i: Int) -> String {
    return prefix + (i < 10 ? "0" : "") + String(i)
}

let lastZ = wireName("z", numBits)

func isInput(_ wire: String) -> Bool {
    return wire.hasPrefix("x") || wire.hasPrefix("y")
}

func firstBit(_ a: String, _ b: String) -> Bool {
    return Set([a, b]) == Set(["x00", "y00"])
}

func findSuspects() -> Set<String> {
    // wire -> operations of the gates that read it
    var readers: [String: Set<String>] = [:]
    for gate in gates.values {
        readers[gate.a, default: []].insert(gate.op)
        readers[gate.b, default: []].insert(gate.op)
    }

    var suspects = Set<String>()
    for (out, gate) in gates {
        let isZ = out.hasPrefix("z")
        let readBy = readers[out] ?? []
        // Every output bit is an XOR except the last one, which is the final carry
        if isZ && out != lastZ && gate.op != "XOR" { suspects.insert(out) }
        if out == lastZ && gate.op != "OR" { suspects.insert(out) }
        // An XOR of two internal wires can only be the one producing a z bit
        if gate.op == "XOR" && !isInput(gate.a) && !isZ { suspects.insert(out) }
        // The partial sum of x_i and y_i has to go into the XOR of the next level
        if gate.op == "XOR" && isInput(gate.a) && !firstBit(gate.a, gate.b) && !readBy.contains("XOR") { suspects.insert(out) }
        // Both carry halves are only combined by an OR (except bit 0, whose
        // carry goes straight into bit 1)
        if gate.op == "AND" && !firstBit(gate.a, gate.b) && readBy != ["OR"] { suspects.insert(out) }
    }
    return suspects
}

// A bad swap can create a loop, which a correct adder never has
func evaluate(_ gates: Gates, _ values: inout [String: Int], _ wire: String, _ depth: Int) -> Int? {
    if let known = values[wire] { return known }
    if depth > gates.count { return nil }
    let gate = gates[wire]!
    guard let valueA = evaluate(gates, &values, gate.a, depth + 1) else { return nil }
    guard let valueB = evaluate(gates, &values, gate.b, depth + 1) else { return nil }
    let res = operation(gate.op, valueA, valueB)
    values[wire] = res
    return res
}

func add(_ gates: Gates, _ x: Int, _ y: Int) -> Int? {
    var values: [String: Int] = [:]
    for i in 0..<numBits {
        values[wireName("x", i)] = x >> i & 1
        values[wireName("y", i)] = y >> i & 1
    }
    var total = 0
    for i in 0...numBits {
        guard let bit = evaluate(gates, &values, wireName("z", i), 0) else { return nil }
        total |= bit << i
    }
    return total
}

func addsCorrectly(_ gates: Gates) -> Bool {
    // A small generator, as any random numbers will do
    var state: UInt64 = 1
    func random() -> Int {
        state = state &* 6364136223846793005 &+ 1442695040888963407
        return Int(state >> 16)
    }
    let limit = (1 << numBits) - 1
    var tests = [(limit, 1), (limit, limit), (0, 0)]
    for _ in 0..<30 {
        let x = random() & limit
        let y = random() & limit
        tests.append((x, y))
    }
    return tests.allSatisfy { add(gates, $0.0, $0.1) == $0.0 + $0.1 }
}

// Tries every way of splitting the wires into pairs, swapping them on top of the circuit
func somePairingWorks(_ items: [String], _ swapped: Gates) -> Bool {
    if items.isEmpty { return addsCorrectly(swapped) }
    let first = items[0]
    let rest = Array(items[1...])
    for (i, other) in rest.enumerated() {
        var remaining = rest
        remaining.remove(at: i)
        var next = swapped
        next[first] = swapped[other]
        next[other] = swapped[first]
        if somePairingWorks(remaining, next) { return true }
    }
    return false
}

// An adder has one output bit per input bit plus the final carry; the
// examples don't, so there's nothing to fix in them
if zWires.count != numBits + 1 {
    print("Part 2: this circuit isn't an adder")
} else {
    let suspects = findSuspects().sorted()

    // Double check the suspects by finding the swaps that make it add correctly
    if somePairingWorks(suspects, gates) {
        print("Part 2 res: \(suspects.joined(separator: ","))")
    } else {
        print("Part 2: no pairing of the suspicious wires makes the circuit add correctly")
    }
}
