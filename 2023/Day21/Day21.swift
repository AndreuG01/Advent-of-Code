import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

struct Pos: Hashable {
    var row: Int
    var col: Int
}

let directions = [(-1, 0), (1, 0), (0, -1), (0, 1)]
let rock = UInt8(ascii: "#")

let fileContent = readLines().map { Array($0.utf8) }
let numRows = fileContent.count
let numCols = fileContent[0].count

var start = Pos(row: 0, col: 0)
for (i, line) in fileContent.enumerated() {
    if let col = line.firstIndex(of: UInt8(ascii: "S")) { start = Pos(row: i, col: col) }
}

func wrapped(_ value: Int, _ size: Int) -> Int {
    return (value % size + size) % size
}

// The map repeats forever, and the frontier grows in a regular way: the plots
// reachable every two map widths follow a quadratic. Walks until the second
// differences settle, then extends the sequence up to the target
func infiniteCounts(_ target: Int) -> Int {
    let period = 2 * numRows
    let remainder = target % period

    var visited: Set<Pos> = [start]
    var frontier = [start]
    var reached = [1, 0]  // Plots first reached at an even and at an odd number of steps
    var values: [Int] = []
    var step = 0
    while true {
        if step % period == remainder {
            values.append(reached[step % 2])
            if step == target { return values.last! }
            if values.count >= 5 {
                let firstDiffs = (1..<values.count).map { values[$0] - values[$0 - 1] }
                let secondDiffs = (1..<firstDiffs.count).map { firstDiffs[$0] - firstDiffs[$0 - 1] }
                let last = secondDiffs.count - 1
                if secondDiffs[last] == secondDiffs[last - 1] && secondDiffs[last] == secondDiffs[last - 2] {
                    let remaining = (target - step) / period
                    return values.last! + remaining * firstDiffs.last!
                        + secondDiffs[last] * remaining * (remaining + 1) / 2
                }
            }
        }

        step += 1
        var newFrontier: [Pos] = []
        for pos in frontier {
            for (rowDir, colDir) in directions {
                let newPos = Pos(row: pos.row + rowDir, col: pos.col + colDir)
                if fileContent[wrapped(newPos.row, numRows)][wrapped(newPos.col, numCols)] != rock
                    && visited.insert(newPos).inserted {
                    newFrontier.append(newPos)
                }
            }
        }
        reached[step % 2] += newFrontier.count
        frontier = newFrontier
    }
}

// The example asks for 6 steps instead of 64
let example = CommandLine.arguments[1].contains("example")
let steps = example ? 6 : 64

var reachable: Set<Pos> = [start]
for _ in 0..<steps {
    var newReachable = Set<Pos>()
    for pos in reachable {
        for (rowDir, colDir) in directions {
            let newRow = pos.row + rowDir
            let newCol = pos.col + colDir
            if 0 <= newRow && newRow < numRows && 0 <= newCol && newCol < numCols && fileContent[newRow][newCol] != rock {
                newReachable.insert(Pos(row: newRow, col: newCol))
            }
        }
    }
    reachable = newReachable
}

let part1Res = reachable.count

// The example gives the result for 5000 steps
let part2Res = infiniteCounts(example ? 5000 : 26501365)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
