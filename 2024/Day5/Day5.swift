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

var rulesAfter: [Int: Set<Int>] = [:]
var rulesBefore: [Int: Set<Int>] = [:]

func part2(_ line: [Int]) -> Int {
    var goodSorting: [Int] = []  // Reversed
    var queue: [Int] = []
    var mapping: [Int: Int] = [:]
    for v in line {
        mapping[v] = (rulesBefore[v] ?? []).intersection(line).count
    }
    for elem in line where mapping[elem] == 0 {
        queue.append(elem)
    }
    while !queue.isEmpty {
        let curr = queue.removeFirst()
        goodSorting.append(curr)
        for val in rulesAfter[curr] ?? [] {
            if mapping[val] != nil {
                mapping[val]! -= 1
                if mapping[val] == 0 { queue.append(val) }
            }
        }
    }
    return goodSorting[goodSorting.count / 2]
}

func part1(_ line: [Int]) -> Int {
    for i in 0..<line.count {
        if let rules = rulesBefore[line[i]], !rules.isDisjoint(with: line[..<i]) {
            return 0
        }
    }
    return line[line.count / 2]
}

let fileContent = readLines()

var part1Res = 0
var part2Res = 0
var addingRules = true
for line in fileContent {
    if line.isEmpty {
        addingRules = false
        continue
    }
    if addingRules {
        let parts = words(line, "|").map { Int($0)! }
        rulesBefore[parts[0], default: []].insert(parts[1])
        rulesAfter[parts[1], default: []].insert(parts[0])
    } else {
        let pages = words(line, ",").map { Int($0)! }
        let res = part1(pages)
        part1Res += res
        if res == 0 { part2Res += part2(pages) }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
