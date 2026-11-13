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

let program = readText().split(separator: ",").map { Int($0)! }

func run(_ start: [Int]) -> Int {
    var memory = start
    var ip = 0
    while memory[ip] != 99 {
        let a = memory[ip + 1], b = memory[ip + 2], target = memory[ip + 3]
        memory[target] = memory[ip] == 1 ? memory[a] + memory[b] : memory[a] * memory[b]
        ip += 4
    }
    return memory[0]
}

func runWith(_ noun: Int, _ verb: Int) -> Int {
    var memory = program
    memory[1] = noun
    memory[2] = verb
    return run(memory)
}

var part1Res = 0
var part2Res = 0

// The example is too short for the noun and verb of the puzzle: it runs as it is
if program.count <= 12 {
    part1Res = run(program)
} else {
    part1Res = runWith(12, 2)
    for noun in 0..<100 {
        for verb in 0..<100 {
            if runWith(noun, verb) == 19690720 {
                part2Res = 100 * noun + verb
            }
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
