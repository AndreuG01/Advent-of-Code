import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

struct Rule {
    var category: Int?  // Position in "xmas", nil for the last rule of a workflow
    var op: Character
    var value: Int
    var target: String
}

let categories = Array("xmas")
var workflows: [String: [Rule]] = [:]

func isAccepted(_ part: [Int]) -> Bool {
    var name = "in"
    while name != "A" && name != "R" {
        for rule in workflows[name]! {
            var matches = true
            if let category = rule.category {
                matches = rule.op == "<" ? part[category] < rule.value : part[category] > rule.value
            }
            if matches {
                name = rule.target
                break
            }
        }
    }
    return name == "A"
}

// ranges[category] = lowest and highest of the parts still in this branch
func countAccepted(_ name: String, _ original: [(low: Int, high: Int)]) -> Int {
    if name == "R" { return 0 }
    if name == "A" { return original.reduce(1) { $0 * ($1.high - $1.low + 1) } }

    var ranges = original
    var res = 0
    for rule in workflows[name]! {
        guard let category = rule.category else {
            res += countAccepted(rule.target, ranges)
            break
        }

        let (low, high) = ranges[category]
        let matching: (low: Int, high: Int)
        let rest: (low: Int, high: Int)
        if rule.op == "<" {
            matching = (low, min(high, rule.value - 1))
            rest = (max(low, rule.value), high)
        } else {
            matching = (max(low, rule.value + 1), high)
            rest = (low, min(high, rule.value))
        }

        if matching.low <= matching.high {
            var newRanges = ranges
            newRanges[category] = matching
            res += countAccepted(rule.target, newRanges)
        }
        if rest.low > rest.high { break }
        ranges[category] = rest
    }
    return res
}

let fileContent = readLines()
let blank = fileContent.firstIndex(of: "")!

for line in fileContent[..<blank] {
    let pieces = line.dropLast().split(separator: "{").map(String.init)
    var rules: [Rule] = []
    for rule in pieces[1].split(separator: ",").map(String.init) {
        if rule.contains(":") {
            let halves = rule.split(separator: ":").map(String.init)
            let condition = Array(halves[0])
            rules.append(Rule(category: categories.firstIndex(of: condition[0]), op: condition[1],
                              value: Int(String(condition[2...]))!, target: halves[1]))
        } else {
            rules.append(Rule(category: nil, op: " ", value: 0, target: rule))
        }
    }
    workflows[pieces[0]] = rules
}

var part1Res = 0
for line in fileContent[(blank + 1)...] {
    var part = [0, 0, 0, 0]
    for rating in line.dropFirst().dropLast().split(separator: ",") {
        part[categories.firstIndex(of: rating.first!)!] = Int(rating.dropFirst(2))!
    }

    if isAccepted(part) { part1Res += part.reduce(0, +) }
}

let part2Res = countAccepted("in", [(low: Int, high: Int)](repeating: (1, 4000), count: 4))

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
