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
let messages = words(blocks[1], "\n").map { Array($0.utf8) }

// A rule is a letter, or a list of options, each a list of rule numbers
var letters: [Int: UInt8] = [:]
var rules: [Int: [[Int]]] = [:]
for line in words(blocks[0], "\n") {
    let parts = line.components(separatedBy: ": ")
    let number = Int(parts[0])!
    if parts[1].hasPrefix("\"") {
        letters[number] = Array(parts[1].utf8)[1]
    } else {
        rules[number] = parts[1].components(separatedBy: " | ").map { words($0).map { Int($0)! } }
    }
}

// Returns every position where the rule can end when it starts at pos
func match(_ rule: Int, _ message: [UInt8], _ pos: Int) -> Set<Int> {
    if pos >= message.count { return [] }
    if let letter = letters[rule] {
        return message[pos] == letter ? [pos + 1] : []
    }

    var ends = Set<Int>()
    for option in rules[rule]! {
        var positions: Set<Int> = [pos]
        for subRule in option {
            var newPositions = Set<Int>()
            for start in positions {
                newPositions.formUnion(match(subRule, message, start))
            }
            positions = newPositions
        }
        ends.formUnion(positions)
    }
    return ends
}

func countValid() -> Int {
    return messages.filter { match(0, $0, 0).contains($0.count) }.count
}

let part1Res = countValid()

// Part 2: the loops are fine, because every rule uses at least one letter
// before going back to itself, so the matching always ends
rules[8] = [[42], [42, 8]]
rules[11] = [[42, 31], [42, 11, 31]]
let part2Res = countValid()

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
