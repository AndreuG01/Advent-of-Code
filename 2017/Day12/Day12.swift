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

var pipes: [Int: [Int]] = [:]
for line in readLines() {
    // e.g. "2 <-> 0, 3, 4"
    let parts = words(line.replacingOccurrences(of: ",", with: ""))
    pipes[Int(parts[0])!] = parts.dropFirst(2).map { Int($0)! }
}

func findGroup(_ start: Int) -> Set<Int> {
    var group: Set<Int> = [start]
    var pending = [start]
    while let program = pending.popLast() {
        for other in pipes[program]! where group.insert(other).inserted {
            pending.append(other)
        }
    }
    return group
}

let part1Res = findGroup(0).count
var part2Res = 0

var pendingPrograms = Set(pipes.keys)
while let program = pendingPrograms.min() {
    pendingPrograms.subtract(findGroup(program))
    part2Res += 1
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
