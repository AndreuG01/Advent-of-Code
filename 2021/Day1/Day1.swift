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

let numbers = readLines().map { Int($0)! }

var part1Res = 0
var part2Res = 0

for i in 1..<numbers.count where numbers[i] > numbers[i - 1] {
    part1Res += 1
}
for i in 3..<numbers.count {
    let currentSum = numbers[i] + numbers[i - 1] + numbers[i - 2]
    let previousSum = numbers[i - 1] + numbers[i - 2] + numbers[i - 3]
    if currentSum > previousSum { part2Res += 1 }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
