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

func priority(_ repeated: Character) -> Int {
    let value = Int(repeated.asciiValue!)
    if repeated.isLowercase { return value - 97 + 1 }
    return value - 65 + 1 + 26
}

let fileContent = readLines()

var part1Res = 0
var part2Res = 0

for s in fileContent {
    let chars = Array(s)
    let c1 = Set(chars[0..<(chars.count / 2)])
    let c2 = Set(chars[(chars.count / 2)...])
    part1Res += priority(c1.intersection(c2).first!)
}

for i in stride(from: 0, to: fileContent.count, by: 3) {
    let common = Set(fileContent[i]).intersection(Set(fileContent[i + 1])).intersection(Set(fileContent[i + 2]))
    part2Res += priority(common.first!)
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
