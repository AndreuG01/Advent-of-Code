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

func summatory(_ number: Int) -> Int {
    return number * (number + 1) / 2
}

let numbers = words(readText(), ",").map { Int($0)! }.sorted()

// If we sort the numbers, the position closer to all the others is the middle one
let midPosition = numbers[numbers.count / 2]
let part1Res = numbers.reduce(0) { $0 + abs($1 - midPosition) }

let part2Res = (0..<numbers.count).map { i in numbers.reduce(0) { $0 + summatory(abs(i - $1)) } }.min()!

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
