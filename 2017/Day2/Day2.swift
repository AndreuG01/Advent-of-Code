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

var part1Res = 0
var part2Res = 0

for line in readLines() {
    let row = line.split(whereSeparator: { $0 == " " || $0 == "\t" }).map { Int($0)! }
    part1Res += row.max()! - row.min()!
    for a in row {
        for b in row where a != b && a % b == 0 {
            part2Res += a / b
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
