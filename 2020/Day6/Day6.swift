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

for group in readText().components(separatedBy: "\n\n") {
    let people = words(group, "\n").map { Set($0) }
    part1Res += people.reduce(Set<Character>()) { $0.union($1) }.count
    part2Res += people.reduce(people[0]) { $0.intersection($1) }.count
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
