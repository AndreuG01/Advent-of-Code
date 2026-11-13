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

var part1Res = 0
var part2Res = 0

for line in readLines() {
    // e.g. "1-3 a: abcde"
    let parts = words(line)
    let limits = words(parts[0], "-").map { Int($0)! }
    let low = limits[0]
    let high = limits[1]
    let letter = parts[1].first!
    let password = Array(parts[2])

    let count = password.filter { $0 == letter }.count
    if low <= count && count <= high {
        part1Res += 1
    }
    // The positions start at 1, and exactly one of them can have the letter
    if (password[low - 1] == letter) != (password[high - 1] == letter) {
        part2Res += 1
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
