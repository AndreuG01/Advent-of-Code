import Foundation

func readText() -> String {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

let blocks = readText().components(separatedBy: "\n\n")

// (field, low 1, high 1, low 2, high 2)
var rules: [(String, Int, Int, Int, Int)] = []
for line in words(blocks[0], "\n") {
    // e.g. "class: 1-3 or 5-7"
    let parts = line.components(separatedBy: ": ")
    let ranges = parts[1].components(separatedBy: " or ").flatMap { words($0, "-") }.map { Int($0)! }
    rules.append((parts[0], ranges[0], ranges[1], ranges[2], ranges[3]))
}

func fits(_ value: Int, _ rule: (String, Int, Int, Int, Int)) -> Bool {
    return (rule.1 <= value && value <= rule.2) || (rule.3 <= value && value <= rule.4)
}

func parseTicket(_ line: String) -> [Int] {
    return words(line, ",").map { Int($0)! }
}

let myTicket = parseTicket(words(blocks[1], "\n")[1])
let nearbyTickets = words(blocks[2], "\n").dropFirst().map { parseTicket($0) }

var part1Res = 0
var part2Res = 1

var validTickets: [[Int]] = []
for ticket in nearbyTickets {
    let invalid = ticket.filter { value in !rules.contains { fits(value, $0) } }
    part1Res += invalid.reduce(0, +)
    if invalid.isEmpty {
        validTickets.append(ticket)
    }
}

// Part 2: each field starts with the positions where all the tickets fit...
var candidates: [Set<Int>] = rules.map { rule in
    Set((0..<myTicket.count).filter { position in validTickets.allSatisfy { fits($0[position], rule) } })
}

// ...and a field with only one position left takes it from the others
var positions: [Int: Int] = [:]
while positions.count < rules.count {
    for i in 0..<rules.count where candidates[i].count == 1 {
        let position = candidates[i].first!
        positions[i] = position
        for j in 0..<rules.count {
            candidates[j].remove(position)
        }
    }
}

for (rule, position) in positions where rules[rule].0.hasPrefix("departure") {
    part2Res *= myTicket[position]
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
