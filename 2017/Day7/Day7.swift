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

var weights: [String: Int] = [:]
var children: [String: [String]] = [:]
var held: Set<String> = []

for line in readLines() {
    // e.g. "fwft (72) -> ktlj, cntj, xhth"
    let parts = words(line.replacingOccurrences(of: ",", with: ""))
    let name = parts[0]
    weights[name] = Int(parts[1].dropFirst().dropLast())!
    children[name] = Array(parts.dropFirst(3))
    held.formUnion(parts.dropFirst(3))
}

func towerWeight(_ name: String) -> Int {
    return weights[name]! + children[name]!.reduce(0) { $0 + towerWeight($1) }
}

func fixedWeight(_ name: String, _ target: Int) -> Int {
    let above = children[name]!
    let towers = above.map(towerWeight)
    // The odd tower out is the only one with a weight nobody else has
    for (child, tower) in zip(above, towers) {
        if towers.filter({ $0 == tower }).count == 1 && towers.count > 2 {
            let other = towers.first { $0 != tower }!
            return fixedWeight(child, other)
        }
    }
    // The disc above is balanced, so this program is the wrong one
    return weights[name]! + target - towerWeight(name)
}

// The bottom program is the only one nobody holds
let part1Res = weights.keys.first { !held.contains($0) }!
let part2Res = fixedWeight(part1Res, towerWeight(part1Res))

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
