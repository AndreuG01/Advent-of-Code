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

func holds(_ a: Int, _ comparison: String, _ b: Int) -> Bool {
    switch comparison {
    case ">": return a > b
    case "<": return a < b
    case ">=": return a >= b
    case "<=": return a <= b
    case "==": return a == b
    default: return a != b
    }
}

var part2Res = 0

var registers: [String: Int] = [:]
for line in readLines() {
    // e.g. "c inc -20 if c == 10"
    let parts = words(line)
    let amount = Int(parts[2])!
    registers[parts[0], default: 0] += 0
    if holds(registers[parts[4], default: 0], parts[5], Int(parts[6])!) {
        registers[parts[0]]! += parts[1] == "inc" ? amount : -amount
        part2Res = max(part2Res, registers[parts[0]]!)
    }
}

let part1Res = registers.values.max()!

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
