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

struct Point: Hashable {
    var x: Int
    var y: Int
}

let fileContent = readText()

var part2Res = 0

// North, east, south, west: turning right moves one place forward in this list
let directions = [(0, 1), (1, 0), (0, -1), (-1, 0)]

var position = Point(x: 0, y: 0)
var facing = 0
var visited: Set<Point> = [position]
for instruction in fileContent.components(separatedBy: ", ") {
    let turn = instruction.first!
    let blocks = Int(instruction.dropFirst())!
    facing = (facing + (turn == "R" ? 1 : 3)) % 4
    let (dx, dy) = directions[facing]
    // Walk block by block: part 2 also counts the corners we only pass through
    for _ in 0..<blocks {
        position.x += dx
        position.y += dy
        if visited.contains(position) && part2Res == 0 {
            part2Res = abs(position.x) + abs(position.y)
        }
        visited.insert(position)
    }
}

let part1Res = abs(position.x) + abs(position.y)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
