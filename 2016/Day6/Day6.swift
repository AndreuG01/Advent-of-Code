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

let fileContent = readLines().map { Array($0) }

var part1Res = ""
var part2Res = ""

for col in 0..<fileContent[0].count {
    var counts: [Character: Int] = [:]
    for line in fileContent {
        counts[line[col], default: 0] += 1
    }
    part1Res.append(counts.max { $0.value < $1.value }!.key)
    part2Res.append(counts.min { $0.value < $1.value }!.key)
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
