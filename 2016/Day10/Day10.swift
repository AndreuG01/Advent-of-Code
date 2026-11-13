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

var part1Res = 0

// The chips part 1 asks about: the example uses other values
let wanted = inputPath().contains("example") ? [2, 5] : [17, 61]

var chips: [String: [Int: [Int]]] = ["bot": [:], "output": [:]]
var rules: [Int: [(String, Int)]] = [:]
for line in fileContent {
    let parts = words(line)
    if parts[0] == "value" {
        // e.g. "value 5 goes to bot 2"
        chips["bot"]![Int(parts[5])!, default: []].append(Int(parts[1])!)
    } else {
        // e.g. "bot 2 gives low to bot 1 and high to output 0"
        rules[Int(parts[1])!] = [(parts[5], Int(parts[6])!), (parts[10], Int(parts[11])!)]
    }
}

// Only a bot holding two chips can act, and each bot does so exactly once
var ready = chips["bot"]!.filter { $0.value.count == 2 }.map { $0.key }
while let bot = ready.popLast() {
    let held = chips["bot"]![bot]!.sorted()
    chips["bot"]![bot] = []
    if held == wanted {
        part1Res = bot
    }

    for (i, (kind, target)) in rules[bot]!.enumerated() {
        chips[kind]![target, default: []].append(held[i])
        if kind == "bot" && chips["bot"]![target]!.count == 2 {
            ready.append(target)
        }
    }
}

let outputs = chips["output"]!
let part2Res = outputs[0]![0] * outputs[1]![0] * outputs[2]![0]

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
