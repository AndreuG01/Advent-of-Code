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

// rules[colour] = list of (amount, inner colour)
var rules: [String: [(Int, String)]] = [:]
for line in readLines() {
    // e.g. "light red bags contain 1 bright white bag, 2 muted yellow bags."
    let parts = line.dropLast().components(separatedBy: " bags contain ")
    var bags: [(Int, String)] = []
    if parts[1] != "no other bags" {
        for bag in parts[1].components(separatedBy: ", ") {
            let bagWords = words(bag)
            bags.append((Int(bagWords[0])!, "\(bagWords[1]) \(bagWords[2])"))
        }
    }
    rules[parts[0]] = bags
}

var memo: [String: Bool] = [:]

func containsGold(_ colour: String) -> Bool {
    if let res = memo[colour] { return res }
    var res = false
    for (_, inner) in rules[colour]! {
        if inner == "shiny gold" || containsGold(inner) {
            res = true
        }
    }
    memo[colour] = res
    return res
}

func bagsInside(_ colour: String) -> Int {
    return rules[colour]!.reduce(0) { $0 + $1.0 * (1 + bagsInside($1.1)) }
}

let part1Res = rules.keys.filter { containsGold($0) }.count
let part2Res = bagsInside("shiny gold")

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
