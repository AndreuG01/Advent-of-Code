import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

struct Pos: Equatable {
    var row: Int
    var col: Int
}

// The (row, column) movements of each pipe
let pipes: [Character: [Pos]] = [
    "|": [Pos(row: -1, col: 0), Pos(row: 1, col: 0)],
    "-": [Pos(row: 0, col: -1), Pos(row: 0, col: 1)],
    "L": [Pos(row: -1, col: 0), Pos(row: 0, col: 1)],
    "J": [Pos(row: -1, col: 0), Pos(row: 0, col: -1)],
    "7": [Pos(row: 1, col: 0), Pos(row: 0, col: -1)],
    "F": [Pos(row: 1, col: 0), Pos(row: 0, col: 1)],
]

let fileContent = readLines().map { Array($0) }
let numRows = fileContent.count
let numCols = fileContent[0].count

var start = Pos(row: 0, col: 0)
for (i, line) in fileContent.enumerated() {
    if let col = line.firstIndex(of: "S") { start = Pos(row: i, col: col) }
}

// A neighbour is part of the loop if one of its ends points back to S
var direction = Pos(row: 0, col: 0)
for candidate in [Pos(row: -1, col: 0), Pos(row: 1, col: 0), Pos(row: 0, col: -1), Pos(row: 0, col: 1)] {
    let row = start.row + candidate.row
    let col = start.col + candidate.col
    if row < 0 || row >= numRows || col < 0 || col >= numCols { continue }
    let ends = pipes[fileContent[row][col]] ?? []
    if ends.contains(Pos(row: -candidate.row, col: -candidate.col)) {
        direction = candidate
        break
    }
}

// Walk the loop until we are back at S
var loop = [start]
var pos = Pos(row: start.row + direction.row, col: start.col + direction.col)
while pos != start {
    loop.append(pos)
    let ends = pipes[fileContent[pos.row][pos.col]]!
    // Leave through the end we did not come from
    let cameFrom = Pos(row: -direction.row, col: -direction.col)
    direction = ends[0] == cameFrom ? ends[1] : ends[0]
    pos = Pos(row: pos.row + direction.row, col: pos.col + direction.col)
}

let part1Res = loop.count / 2

// Shoelace formula for the area of the loop, and Pick's theorem to go from the
// area to the number of tiles inside it
var area = 0
for i in 0..<loop.count {
    let a = loop[i]
    let b = loop[(i + 1) % loop.count]
    area += a.row * b.col - b.row * a.col
}
let part2Res = abs(area) / 2 - loop.count / 2 + 1

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
