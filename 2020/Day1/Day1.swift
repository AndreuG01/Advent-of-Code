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

let entries = readLines().map { Int($0)! }
let seen = Set(entries)

var part1Res = 0
var part2Res = 0

// For each entry, the one that completes 2020 is known: just check if it exists
for (i, a) in entries.enumerated() {
    if seen.contains(2020 - a) {
        part1Res = a * (2020 - a)
    }
    for b in entries[(i + 1)...] {
        if seen.contains(2020 - a - b) {
            part2Res = a * b * (2020 - a - b)
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
