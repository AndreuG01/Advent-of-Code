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

let wall = -2
let empty = -1

// Runs the robot on the map with every tile `width` cells wide, and returns the sum of the box coordinates
func simulate(_ grid: [[Character]], _ movements: String, _ width: Int) -> Int {
    // cells[x][y] is a wall, empty, or the index of the box on it
    var cells = Array(repeating: Array(repeating: empty, count: grid[0].count * width), count: grid.count)
    var boxes: [[(Int, Int)]] = []
    var currX = 0
    var currY = 0
    for (x, line) in grid.enumerated() {
        for (y, tile) in line.enumerated() {
            if tile == "@" {
                currX = x
                currY = y * width
            } else if tile == "#" {
                for i in 0..<width { cells[x][y * width + i] = wall }
            } else if tile == "O" {
                var positions: [(Int, Int)] = []
                for i in 0..<width {
                    positions.append((x, y * width + i))
                    cells[x][y * width + i] = boxes.count
                }
                boxes.append(positions)
            }
        }
    }

    let offsets: [Character: (Int, Int)] = ["<": (0, -1), "^": (-1, 0), ">": (0, 1), "v": (1, 0)]
    for direction in movements {
        let (dx, dy) = offsets[direction]!
        let newX = currX + dx
        let newY = currY + dy
        if cells[newX][newY] == wall { continue }

        // Every box pushed by the robot or by another pushed box moves, unless one of them hits a wall
        var canMove = true
        var updateBoxes: [Int] = []
        if cells[newX][newY] != empty { updateBoxes.append(cells[newX][newY]) }
        var i = 0
        while i < updateBoxes.count && canMove {
            for (x, y) in boxes[updateBoxes[i]] {
                let touching = cells[x + dx][y + dy]
                if touching == wall {
                    canMove = false
                } else if touching != empty && !updateBoxes.contains(touching) {
                    updateBoxes.append(touching)
                }
            }
            i += 1
        }
        if !canMove { continue }

        for idx in updateBoxes {
            for (x, y) in boxes[idx] { cells[x][y] = empty }
        }
        for idx in updateBoxes {
            for part in 0..<boxes[idx].count {
                boxes[idx][part].0 += dx
                boxes[idx][part].1 += dy
                cells[boxes[idx][part].0][boxes[idx][part].1] = idx
            }
        }
        currX = newX
        currY = newY
    }

    return boxes.reduce(0) { $0 + $1[0].0 * 100 + $1[0].1 }
}

let fileContent = readLines()

var grid: [[Character]] = []
var movements = ""
var readingGrid = true
for line in fileContent {
    if line.isEmpty {
        readingGrid = false
    } else if readingGrid {
        grid.append(Array(line))
    } else {
        movements += line
    }
}

print("Part 1 res: \(simulate(grid, movements, 1))")
print("Part 2 res: \(simulate(grid, movements, 2))")
