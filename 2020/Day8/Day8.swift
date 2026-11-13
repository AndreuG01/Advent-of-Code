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

var program: [(String, Int)] = readLines().map {
    let parts = words($0)
    return (parts[0], Int(parts[1])!)
}

// Returns the accumulator and whether the program reached its end
func run(_ program: [(String, Int)]) -> (Int, Bool) {
    var acc = 0
    var pos = 0
    var visited = Set<Int>()
    while pos < program.count && !visited.contains(pos) {
        visited.insert(pos)
        let (operation, argument) = program[pos]
        if operation == "acc" {
            acc += argument
        }
        pos += operation == "jmp" ? argument : 1
    }
    return (acc, pos >= program.count)
}

let part1Res = run(program).0
var part2Res = 0

// Part 2: try swapping each jmp and nop until the program ends
let swaps = ["jmp": "nop", "nop": "jmp"]
for i in 0..<program.count {
    guard let swapped = swaps[program[i].0] else { continue }
    var fixed = program
    fixed[i].0 = swapped
    let (acc, finished) = run(fixed)
    if finished {
        part2Res = acc
        break
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
