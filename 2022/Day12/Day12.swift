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

struct Position: Hashable {
    let row: Int
    let column: Int
}

let grid = readLines().map { Array($0.utf8) }
let rows = grid.count
let columns = grid[0].count

func height(_ c: UInt8) -> Int {
    if c == UInt8(ascii: "S") { return Int(UInt8(ascii: "a")) }
    if c == UInt8(ascii: "E") { return Int(UInt8(ascii: "z")) }
    return Int(c)
}

// Breadth first search. It goes backwards from the end, so both parts can start from E:
// going from a to b backwards is a forwards step from b to a
func shortestPath(_ start: Position, _ goals: Set<Position>) -> Int {
    var visited: Set<Position> = [start]
    var frontier = [start]
    var cost = 0
    while !frontier.isEmpty {
        var nextFrontier: [Position] = []
        for position in frontier {
            if goals.contains(position) { return cost }
            for (a, b) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
                let next = Position(row: position.row + a, column: position.column + b)
                if next.row < 0 || next.row >= rows || next.column < 0 || next.column >= columns { continue }
                if visited.contains(next) { continue }
                if height(grid[position.row][position.column]) <= height(grid[next.row][next.column]) + 1 {
                    visited.insert(next)
                    nextFrontier.append(next)
                }
            }
        }
        frontier = nextFrontier
        cost += 1
    }
    return -1
}

var start = Position(row: 0, column: 0)
var end = start
var lowest: Set<Position> = []
for i in 0..<rows {
    for j in 0..<columns {
        let position = Position(row: i, column: j)
        if grid[i][j] == UInt8(ascii: "S") { start = position }
        if grid[i][j] == UInt8(ascii: "E") { end = position }
        if height(grid[i][j]) == Int(UInt8(ascii: "a")) { lowest.insert(position) }
    }
}

let part1Res = shortestPath(end, [start])
let part2Res = shortestPath(end, lowest)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
