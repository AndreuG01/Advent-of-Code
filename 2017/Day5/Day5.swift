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

func countSteps(_ start: [Int], strange: Bool) -> Int {
    var offsets = start
    var position = 0
    var steps = 0
    while position >= 0 && position < offsets.count {
        let jump = offsets[position]
        offsets[position] += strange && jump >= 3 ? -1 : 1
        position += jump
        steps += 1
    }
    return steps
}

let offsets = readLines().map { Int($0)! }

let part1Res = countSteps(offsets, strange: false)
let part2Res = countSteps(offsets, strange: true)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
