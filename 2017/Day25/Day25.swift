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

struct Rule {
    let write: Int
    let move: Int
    let nextState: Int
}

func lastWord(_ line: String) -> String {
    return words(line.trimmingCharacters(in: CharacterSet(charactersIn: ".:"))).last!
}

func runMachine(_ rules: [[Rule]], _ firstState: Int, _ steps: Int) -> Int {
    // The tape as an array that grows in both directions from its middle
    var tape = [Int](repeating: 0, count: 2 * steps + 3)
    var cursor = steps + 1
    var state = firstState
    for _ in 0..<steps {
        let rule = rules[state][tape[cursor]]
        tape[cursor] = rule.write
        cursor += rule.move
        state = rule.nextState
    }
    return tape.reduce(0, +)
}

func stateIndex(_ name: String) -> Int {
    return Int(name.utf8.first!) - 65
}

let lines = readLines()
let firstState = stateIndex(lastWord(lines[0]))
let steps = Int(words(lines[1])[5])!

// rules[state][value] = what to do
var rules: [[Rule]] = []
for start in stride(from: 3, to: lines.count, by: 10) {
    var rule: [Rule] = []
    for first in [start + 2, start + 6] {
        rule.append(Rule(
            write: Int(lastWord(lines[first]))!,
            move: lastWord(lines[first + 1]) == "right" ? 1 : -1,
            nextState: stateIndex(lastWord(lines[first + 2]))))
    }
    rules.append(rule)
}

let part1Res = runMachine(rules, firstState, steps)
let part2Res = 0

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
