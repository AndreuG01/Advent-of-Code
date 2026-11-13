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

let clean = 0
let infectedState = 2
let flagged = 3

// A node as one number, so it hashes fast: the map stays near the origin
func key(_ row: Int, _ col: Int) -> Int {
    return row * 1_000_000 + col
}

func firstVirus(_ start: Set<Int>, _ startRow: Int, _ startCol: Int) -> Int {
    var infected = start
    var row = startRow
    var col = startCol
    var dRow = -1
    var dCol = 0
    var infections = 0
    for _ in 0..<10_000 {
        if infected.contains(key(row, col)) {
            (dRow, dCol) = (dCol, -dRow)  // right
            infected.remove(key(row, col))
        } else {
            (dRow, dCol) = (-dCol, dRow)  // left
            infected.insert(key(row, col))
            infections += 1
        }
        row += dRow
        col += dCol
    }
    return infections
}

// Nodes go clean -> weakened -> infected -> flagged -> clean
func evolvedVirus(_ start: Set<Int>, _ startRow: Int, _ startCol: Int) -> Int {
    var nodes: [Int: Int] = [:]
    for node in start {
        nodes[node] = infectedState
    }
    var row = startRow
    var col = startCol
    var dRow = -1
    var dCol = 0
    var infections = 0
    for _ in 0..<10_000_000 {
        let node = key(row, col)
        let state = nodes[node] ?? clean
        if state == clean {
            (dRow, dCol) = (-dCol, dRow)  // left
        } else if state == infectedState {
            (dRow, dCol) = (dCol, -dRow)  // right
        } else if state == flagged {
            (dRow, dCol) = (-dRow, -dCol)  // back
        } else {
            infections += 1  // a weakened node becomes infected
        }
        nodes[node] = (state + 1) % 4
        row += dRow
        col += dCol
    }
    return infections
}

let lines = readLines()
var infected: Set<Int> = []
for (row, line) in lines.enumerated() {
    for (col, node) in line.enumerated() where node == "#" {
        infected.insert(key(row, col))
    }
}

let part1Res = firstVirus(infected, lines.count / 2, lines[0].count / 2)
let part2Res = evolvedVirus(infected, lines.count / 2, lines[0].count / 2)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
