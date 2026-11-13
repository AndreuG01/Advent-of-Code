import Foundation

func readText() -> String {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

let grid = readLines().map { Array($0) }
let rows = grid.count
let cols = grid[0].count
let directions = [(-1, -1), (-1, 0), (-1, 1), (0, -1), (0, 1), (1, -1), (1, 0), (1, 1)]

func inside(_ r: Int, _ c: Int) -> Bool {
    return 0 <= r && r < rows && 0 <= c && c < cols
}

func adjacentSeats(_ row: Int, _ col: Int) -> [Int] {
    var res: [Int] = []
    for (dRow, dCol) in directions {
        let r = row + dRow
        let c = col + dCol
        if inside(r, c) && grid[r][c] != "." {
            res.append(r * cols + c)
        }
    }
    return res
}

func visibleSeats(_ row: Int, _ col: Int) -> [Int] {
    var res: [Int] = []
    for (dRow, dCol) in directions {
        var r = row + dRow
        var c = col + dCol
        while inside(r, c) {
            if grid[r][c] != "." {
                res.append(r * cols + c)
                break
            }
            r += dRow
            c += dCol
        }
    }
    return res
}

func simulate(_ neighboursOf: (Int, Int) -> [Int], _ tolerance: Int) -> Int {
    // The neighbours of a seat never change, so they are found only once
    var neighbours: [(Int, [Int])] = []
    for row in 0..<rows {
        for col in 0..<cols where grid[row][col] != "." {
            neighbours.append((row * cols + col, neighboursOf(row, col)))
        }
    }

    var occupied = [Bool](repeating: false, count: rows * cols)
    while true {
        var newOccupied = [Bool](repeating: false, count: rows * cols)
        for (seat, seats) in neighbours {
            var count = 0
            for other in seats where occupied[other] {
                count += 1
            }
            if (!occupied[seat] && count == 0) || (occupied[seat] && count < tolerance) {
                newOccupied[seat] = true
            }
        }
        if newOccupied == occupied {
            return occupied.filter { $0 }.count
        }
        occupied = newOccupied
    }
}

let part1Res = simulate(adjacentSeats, 4)
let part2Res = simulate(visibleSeats, 5)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
