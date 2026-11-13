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
    let passphrase = words(line)
    if Set(passphrase).count == passphrase.count {
        part1Res += 1
    }

    // Anagrams have the same letters once sorted
    let sortedWords = passphrase.map { String($0.sorted()) }
    if Set(sortedWords).count == sortedWords.count {
        part2Res += 1
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
