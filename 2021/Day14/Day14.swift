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

let fileContent = readLines()

let polymerTemplate = Array(fileContent[0])
var intersectionRules: [String: String] = [:]
for line in fileContent[2...] {
    let rule = line.components(separatedBy: " -> ")
    intersectionRules[rule[0]] = rule[1]
}

// The polymer doubles each step, so only count how many times each pair appears
var pairOccurrences: [String: Int] = [:]
for j in 0..<(polymerTemplate.count - 1) {
    pairOccurrences[String(polymerTemplate[j...(j + 1)]), default: 0] += 1
}

func score(_ pairOccurrences: [String: Int]) -> Int {
    // Every letter is the first of a pair, except the last letter of the polymer, which never changes
    var letterOccurrences: [Character: Int] = [polymerTemplate.last!: 1]
    for (pair, count) in pairOccurrences {
        letterOccurrences[pair.first!, default: 0] += count
    }
    return letterOccurrences.values.max()! - letterOccurrences.values.min()!
}

var part1Res = 0
for i in 0..<40 {
    var newOccurrences: [String: Int] = [:]
    for (pair, count) in pairOccurrences {
        let inserted = intersectionRules[pair]!
        newOccurrences[String(pair.first!) + inserted, default: 0] += count
        newOccurrences[inserted + String(pair.last!), default: 0] += count
    }
    pairOccurrences = newOccurrences
    if i == 9 { part1Res = score(pairOccurrences) }
}

let part2Res = score(pairOccurrences)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
