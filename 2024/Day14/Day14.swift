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

var numRows = 0
var numCols = 0

func printGrid(_ positions: [(Int, Int)]) {
    var posDict: [Int: Int] = [:]
    for (x, y) in positions {
        posDict[x * numCols + y, default: 0] += 1
    }
    for x in 0..<numRows {
        var row = ""
        for y in 0..<numCols {
            if let count = posDict[x * numCols + y] {
                row += String(count)
            } else {
                row += "."
            }
        }
        print(row)
    }
}

func part1(_ finalPositions: [(Int, Int)]) -> Int {
    var first = 0
    var second = 0
    var third = 0
    var fourth = 0
    for (x, y) in finalPositions {
        if x < numRows / 2 && y < numCols / 2 { first += 1 }
        if x > numRows / 2 && y < numCols / 2 { second += 1 }
        if x < numRows / 2 && y > numCols / 2 { third += 1 }
        if x > numRows / 2 && y > numCols / 2 { fourth += 1 }
    }
    return first * second * third * fourth
}

func getConnectedComponents(_ positions: [(Int, Int)]) -> Int {
    var grid = Array(repeating: Array(repeating: 0, count: numCols), count: numRows)
    for (r, c) in positions {
        grid[r][c] = 1
    }

    var count = 0
    for (startRow, startCol) in positions where grid[startRow][startCol] == 1 {
        count += 1
        // Visited cells are marked with a 2
        var queue = [(startRow, startCol)]
        grid[startRow][startCol] = 2
        while let (r, c) = queue.popLast() {
            for (dr, dc) in [(-1, 0), (1, 0), (0, -1), (0, 1)] {
                let nr = r + dr
                let nc = c + dc
                if nr >= 0 && nr < numRows && nc >= 0 && nc < numCols && grid[nr][nc] == 1 {
                    grid[nr][nc] = 2
                    queue.append((nr, nc))
                }
            }
        }
    }
    return count
}

let fileContent = readLines()

var positions: [(Int, Int)] = []
var velocities: [(Int, Int)] = []
for line in fileContent {
    // "p=0,4 v=3,-3"
    let parts = words(line)
    let p = words(String(parts[0].dropFirst(2)), ",").map { Int($0)! }
    let v = words(String(parts[1].dropFirst(2)), ",").map { Int($0)! }
    positions.append((p[1], p[0]))
    velocities.append((v[1], v[0]))
    numRows = max(numRows, p[1] + 1)
    numCols = max(numCols, p[0] + 1)
}

let numSteps = 10000
var part1Res = 0
var part2Res = 0
var part2Positions: [(Int, Int)] = []
for i in 0..<numSteps {
    for robot in 0..<positions.count {
        let (x, y) = positions[robot]
        let (vx, vy) = velocities[robot]
        positions[robot] = (((x + vx) % numRows + numRows) % numRows, ((y + vy) % numCols + numCols) % numCols)
    }
    if i == 99 { part1Res = part1(positions) }
    if getConnectedComponents(positions) <= 300 {  // 300 found by trial and error
        part2Res = i + 1
        part2Positions = positions
        break
    }
}

print("Part 1 res: \(part1Res)")
printGrid(part2Positions)
print("Part 2 res: \(part2Res)")
