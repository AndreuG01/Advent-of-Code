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

let valley = readLines().map { Array($0.utf8) }
let rows = valley.count
let columns = valley[0].count

// The blizzards never change, so look back in the map instead of moving them
func isFree(_ row: Int, _ column: Int, _ time: Int) -> Bool {
    if row < 0 || row >= rows || valley[row][column] == UInt8(ascii: "#") { return false }
    if row == 0 || row == rows - 1 { return true }  // the blizzards never reach the entrance and the exit

    let height = rows - 2
    let width = columns - 2
    let r = row - 1
    let c = column - 1
    if valley[row][1 + ((c - time) % width + width) % width] == UInt8(ascii: ">") { return false }
    if valley[row][1 + (c + time) % width] == UInt8(ascii: "<") { return false }
    if valley[1 + ((r - time) % height + height) % height][column] == UInt8(ascii: "v") { return false }
    if valley[1 + (r + time) % height][column] == UInt8(ascii: "^") { return false }
    return true
}

// Breadth first search, minute by minute. Returns the minute of arrival.
func travel(_ from: Position, _ to: Position, _ startTime: Int) -> Int {
    var time = startTime
    var positions: Set<Position> = [from]
    while true {
        time += 1
        var nextPositions: Set<Position> = []
        for position in positions {
            for (i, j) in [(0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)] {
                if isFree(position.row + i, position.column + j, time) {
                    nextPositions.insert(Position(row: position.row + i, column: position.column + j))
                }
            }
        }
        if nextPositions.contains(to) { return time }
        positions = nextPositions
    }
}

let start = Position(row: 0, column: valley[0].firstIndex(of: UInt8(ascii: "."))!)
let goal = Position(row: rows - 1, column: valley[rows - 1].firstIndex(of: UInt8(ascii: "."))!)

let part1Res = travel(start, goal, 0)
let back = travel(goal, start, part1Res)
let part2Res = travel(start, goal, back)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
