import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

let rock = UInt8(ascii: "O"), cube = UInt8(ascii: "#"), empty = UInt8(ascii: ".")

func tiltNorth(_ grid: inout [[UInt8]]) {
    for col in 0..<grid[0].count {
        var free = 0  // First row a rock rolling north can reach
        for row in 0..<grid.count {
            if grid[row][col] == cube {
                free = row + 1
            } else if grid[row][col] == rock {
                grid[row][col] = empty
                grid[free][col] = rock
                free += 1
            }
        }
    }
}

// Clockwise: after this, the old west side is the new north side
func rotate(_ grid: [[UInt8]]) -> [[UInt8]] {
    return (0..<grid[0].count).map { j in grid.reversed().map { $0[j] } }
}

func totalLoad(_ grid: [[UInt8]]) -> Int {
    var res = 0
    for (i, row) in grid.enumerated() {
        res += row.filter { $0 == rock }.count * (grid.count - i)
    }
    return res
}

func spinCycle(_ original: [[UInt8]]) -> [[UInt8]] {
    var grid = original
    for _ in 0..<4 {  // North, west, south and east
        tiltNorth(&grid)
        grid = rotate(grid)
    }
    return grid
}

let fileContent = readLines().map { Array($0.utf8) }

var tilted = fileContent
tiltNorth(&tilted)
let part1Res = totalLoad(tilted)

// The platform ends up repeating itself, so only the position in the loop matters
let totalCycles = 1000000000
var part2Res = 0
var grid = fileContent
var seen: [[[UInt8]]: Int] = [:]
var loads: [Int] = []
var cycle = 0
while true {
    if let start = seen[grid] {
        let loopLength = cycle - start
        part2Res = loads[start + (totalCycles - start) % loopLength]
        break
    }
    seen[grid] = cycle
    loads.append(totalLoad(grid))
    grid = spinCycle(grid)
    cycle += 1
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
