import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readRaw() -> String {
    return try! String(contentsOfFile: inputPath(), encoding: .utf8)
}

func readText() -> String {
    return readRaw().trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

let fileContent = readText()

let calories = fileContent.components(separatedBy: "\n\n").map { elf in
    words(elf, "\n").reduce(0) { $0 + Int($1)! }
}.sorted(by: >)

let part1Res = calories[0]
let part2Res = calories[0..<3].reduce(0, +)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
