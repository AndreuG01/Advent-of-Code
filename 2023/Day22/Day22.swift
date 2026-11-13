import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

struct Column: Hashable {
    var x: Int
    var y: Int
}

var bricks: [[Int]] = []
for line in readLines() {
    bricks.append(line.split(whereSeparator: { $0 == "," || $0 == "~" }).map { Int($0)! })
}

// Lowest bricks first, so each one falls onto bricks that have already settled
bricks.sort { min($0[2], $0[5]) < min($1[2], $1[5]) }

// (x, y) -> (height of the highest cube, brick it belongs to)
var heights: [Column: (height: Int, brick: Int)] = [:]
var supportedBy = [Set<Int>](repeating: [], count: bricks.count)  // supportedBy[i] = bricks that hold brick i
var supports = [[Int]](repeating: [], count: bricks.count)  // supports[i] = bricks that brick i holds

for (i, brick) in bricks.enumerated() {
    var columns: [Column] = []
    for x in min(brick[0], brick[3])...max(brick[0], brick[3]) {
        for y in min(brick[1], brick[4])...max(brick[1], brick[4]) {
            columns.append(Column(x: x, y: y))
        }
    }

    let floor = columns.map { heights[$0]?.height ?? 0 }.max()!

    for column in columns {
        if let entry = heights[column], entry.height == floor { supportedBy[i].insert(entry.brick) }
    }
    for below in supportedBy[i] { supports[below].append(i) }

    let top = floor + abs(brick[5] - brick[2]) + 1
    for column in columns { heights[column] = (top, i) }
}

// A brick is safe if everything it holds has another support
let part1Res = supports.filter { held in held.allSatisfy { supportedBy[$0].count > 1 } }.count

// Part 2: bricks are in falling order, so one pass finds everything that falls
var part2Res = 0
for i in 0..<bricks.count {
    var fallen = [Bool](repeating: false, count: bricks.count)
    fallen[i] = true
    for j in (i + 1)..<max(i + 1, bricks.count) {
        if !supportedBy[j].isEmpty && supportedBy[j].allSatisfy({ fallen[$0] }) {
            fallen[j] = true
            part2Res += 1
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
