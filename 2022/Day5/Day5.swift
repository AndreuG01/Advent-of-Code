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

func tops(_ stacks: [[Character]]) -> String {
    return String(stacks.filter { !$0.isEmpty }.map { $0[0] })
}

let fileContent = readRaw().split(separator: "\n").map(String.init)

// Not using a stack since the input comes in reverse order: position 0 is the top
var stacksPart1 = [[Character]](repeating: [], count: 10)
var stacksPart2 = stacksPart1
var fillDone = false

for line in fileContent {
    if line.hasPrefix("move") {
        let parts = words(line)
        let how = Int(parts[1])!
        let from = Int(parts[3])! - 1
        let to = Int(parts[5])! - 1

        for _ in 0..<how {
            stacksPart1[to].insert(stacksPart1[from].removeFirst(), at: 0)
        }
        stacksPart2[to] = Array(stacksPart2[from][0..<how]) + stacksPart2[to]
        stacksPart2[from].removeFirst(how)
    } else {
        for (i, char) in line.enumerated() {
            if char == "1" { fillDone = true }
            if !fillDone && char != " " && char != "[" && char != "]" {
                stacksPart1[(i + 1) / 4].append(char)
                stacksPart2[(i + 1) / 4].append(char)
            }
        }
    }
}

let part1Res = tops(stacksPart1)
let part2Res = tops(stacksPart2)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
