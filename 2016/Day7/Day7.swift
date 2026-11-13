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

func hasAbba(_ part: [UInt8]) -> Bool {
    if part.count < 4 { return false }
    for i in 0..<(part.count - 3) where part[i] == part[i + 3] && part[i + 1] == part[i + 2] && part[i] != part[i + 1] {
        return true
    }
    return false
}

func supportsTls(_ supernets: [[UInt8]], _ hypernets: [[UInt8]]) -> Bool {
    return supernets.contains { hasAbba($0) } && !hypernets.contains { hasAbba($0) }
}

func contains(_ part: [UInt8], _ bab: [UInt8]) -> Bool {
    if part.count < 3 { return false }
    return (0..<(part.count - 2)).contains { Array(part[$0..<($0 + 3)]) == bab }
}

func supportsSsl(_ supernets: [[UInt8]], _ hypernets: [[UInt8]]) -> Bool {
    for part in supernets where part.count >= 3 {
        for i in 0..<(part.count - 2) where part[i] == part[i + 2] && part[i] != part[i + 1] {
            let bab = [part[i + 1], part[i], part[i + 1]]
            if hypernets.contains(where: { contains($0, bab) }) {
                return true
            }
        }
    }
    return false
}

let fileContent = readLines()

var part1Res = 0
var part2Res = 0

for line in fileContent {
    // Splitting on the brackets leaves the hypernet sequences at the odd positions
    let parts = line.split(omittingEmptySubsequences: false) { $0 == "[" || $0 == "]" }.map { Array($0.utf8) }
    let supernets = stride(from: 0, to: parts.count, by: 2).map { parts[$0] }
    let hypernets = stride(from: 1, to: parts.count, by: 2).map { parts[$0] }
    if supportsTls(supernets, hypernets) { part1Res += 1 }
    if supportsSsl(supernets, hypernets) { part2Res += 1 }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
