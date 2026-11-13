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

var monkeys: [String: [String]] = [:]

func evaluate(_ name: String) -> Int {
    let job = monkeys[name]!
    if job.count == 1 { return Int(job[0])! }
    let left = evaluate(job[0])
    let right = evaluate(job[2])
    switch job[1] {
    case "+": return left + right
    case "-": return left - right
    case "*": return left * right
    default: return left / right
    }
}

func dependsOnHuman(_ name: String) -> Bool {
    if name == "humn" { return true }
    let job = monkeys[name]!
    return job.count == 3 && (dependsOnHuman(job[0]) || dependsOnHuman(job[2]))
}

// Goes down the side with humn, undoing each operation so that name gives target
func solveHuman(_ name: String, _ target: Int) -> Int {
    if name == "humn" { return target }
    let job = monkeys[name]!
    if dependsOnHuman(job[0]) {
        let right = evaluate(job[2])
        switch job[1] {
        case "+": return solveHuman(job[0], target - right)
        case "-": return solveHuman(job[0], target + right)
        case "*": return solveHuman(job[0], target / right)
        default: return solveHuman(job[0], target * right)
        }
    }
    let left = evaluate(job[0])
    switch job[1] {
    case "+": return solveHuman(job[2], target - left)
    case "-": return solveHuman(job[2], left - target)
    case "*": return solveHuman(job[2], target / left)
    default: return solveHuman(job[2], left / target)
    }
}

for line in readLines() {
    let parts = line.components(separatedBy: ": ")
    monkeys[parts[0]] = words(parts[1])
}

let part1Res = evaluate("root")

let root = monkeys["root"]!
let part2Res = dependsOnHuman(root[0]) ? solveHuman(root[0], evaluate(root[2])) : solveHuman(root[2], evaluate(root[0]))

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
