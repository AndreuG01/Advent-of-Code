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

let fileContent = readLines() + [""]

var locks: [[Int]] = []
var keys: [[Int]] = []
var schematic: [[Character]] = []
var space = 0
for line in fileContent {
    if !line.isEmpty {
        schematic.append(Array(line))
        continue
    }
    // Height of each column, not counting the full row at the top (locks) or
    // at the bottom (keys)
    let heights = (0..<schematic[0].count).map { col in
        schematic.filter { $0[col] == "#" }.count - 1
    }
    if schematic[0][0] == "#" {
        locks.append(heights)
    } else {
        keys.append(heights)
    }
    // The space a pin and a key can share is everything between the top and bottom rows
    space = schematic.count - 2
    schematic = []
}

var part1Res = 0
for lock in locks {
    for key in keys {
        if zip(lock, key).allSatisfy({ $0 + $1 <= space }) { part1Res += 1 }
    }
}

print("Part 1 res: \(part1Res)")
