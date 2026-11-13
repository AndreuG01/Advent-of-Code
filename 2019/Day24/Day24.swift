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

struct Cell: Hashable {
    let x: Int
    let y: Int
    let level: Int
}

func flatNeighbours(_ bug: Cell) -> [Cell] {
    var cells: [Cell] = []
    for (dx, dy) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
        let nx = bug.x + dx, ny = bug.y + dy
        if 0 <= nx && nx < 5 && 0 <= ny && ny < 5 {
            cells.append(Cell(x: nx, y: ny, level: bug.level))
        }
    }
    return cells
}

func recursiveNeighbours(_ bug: Cell) -> [Cell] {
    var cells: [Cell] = []
    for (dx, dy) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
        let nx = bug.x + dx, ny = bug.y + dy
        if nx < 0 || nx > 4 || ny < 0 || ny > 4 {
            // Out of this grid: the tile next to the centre, one level up
            cells.append(Cell(x: 2 + dx, y: 2 + dy, level: bug.level - 1))
        } else if nx == 2 && ny == 2 {
            // Into the centre: the whole facing edge, one level down
            for i in 0..<5 {
                if dx != 0 {
                    cells.append(Cell(x: dx == 1 ? 0 : 4, y: i, level: bug.level + 1))
                } else {
                    cells.append(Cell(x: i, y: dy == 1 ? 0 : 4, level: bug.level + 1))
                }
            }
        } else {
            cells.append(Cell(x: nx, y: ny, level: bug.level))
        }
    }
    return cells
}

func step(_ bugs: Set<Cell>, _ neighbours: (Cell) -> [Cell]) -> Set<Cell> {
    var counts: [Cell: Int] = [:]
    for bug in bugs {
        for cell in neighbours(bug) {
            counts[cell, default: 0] += 1
        }
    }
    var newBugs: Set<Cell> = []
    for (cell, count) in counts where count == 1 || (count == 2 && !bugs.contains(cell)) {
        newBugs.insert(cell)
    }
    return newBugs
}

func biodiversity(_ bugs: Set<Cell>) -> Int {
    return bugs.reduce(0) { $0 + 1 << ($1.y * 5 + $1.x) }
}

var bugs: Set<Cell> = []
for (y, line) in readLines().enumerated() {
    for (x, char) in line.enumerated() where char == "#" {
        bugs.insert(Cell(x: x, y: y, level: 0))
    }
}

var seen: Set<Int> = []
var state = bugs
while !seen.contains(biodiversity(state)) {
    seen.insert(biodiversity(state))
    state = step(state, flatNeighbours)
}
let part1Res = biodiversity(state)

state = bugs.filter { !($0.x == 2 && $0.y == 2) }
for _ in 0..<200 {
    state = step(state, recursiveNeighbours)
}
let part2Res = state.count

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
