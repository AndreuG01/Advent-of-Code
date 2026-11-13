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

let WIDE = 7
let PROFILE_ROWS = 32

// Each rock as its cells, from its bottom left corner
let ROCKS: [[(x: Int, y: Int)]] = [
    [(0, 0), (1, 0), (2, 0), (3, 0)],
    [(1, 0), (0, 1), (1, 1), (2, 1), (1, 2)],
    [(0, 0), (1, 0), (2, 0), (2, 1), (2, 2)],
    [(0, 0), (0, 1), (0, 2), (0, 3)],
    [(0, 0), (1, 0), (0, 1), (1, 1)],
]

func fits(_ rock: [(x: Int, y: Int)], _ x: Int, _ y: Int, _ chamber: [Int]) -> Bool {
    for cell in rock {
        let cellX = x + cell.x
        let cellY = y + cell.y
        if cellX < 0 || cellX >= WIDE || cellY < 0 { return false }
        if cellY < chamber.count && chamber[cellY] & (1 << cellX) != 0 { return false }
    }
    return true
}

func towerHeight(_ jets: [UInt8], _ totalRocks: Int) -> Int {
    var chamber: [Int] = []  // every row is a bitmask of its cells
    var seen: [[Int]: (rocks: Int, height: Int)] = [:]
    var rockNum = 0
    var skippedHeight = 0
    var jet = 0

    while rockNum < totalRocks {
        let rock = ROCKS[rockNum % 5]
        var x = 2
        var y = chamber.count + 3
        while true {
            let push = jets[jet] == UInt8(ascii: ">") ? 1 : -1
            jet = (jet + 1) % jets.count
            if fits(rock, x + push, y, chamber) { x += push }
            if !fits(rock, x, y - 1, chamber) { break }
            y -= 1
        }
        for cell in rock {
            while chamber.count <= y + cell.y { chamber.append(0) }
            chamber[y + cell.y] |= 1 << (x + cell.x)
        }
        rockNum += 1

        // Same rock, same jet and same top of the tower: everything repeats from here, so skip whole cycles
        if skippedHeight == 0 && chamber.count >= PROFILE_ROWS {
            let key = [rockNum % 5, jet] + chamber.suffix(PROFILE_ROWS)
            if let previous = seen[key] {
                let cycleRocks = rockNum - previous.rocks
                let cycleHeight = chamber.count - previous.height
                let cycles = (totalRocks - rockNum) / cycleRocks
                rockNum += cycles * cycleRocks
                skippedHeight = cycles * cycleHeight
            } else {
                seen[key] = (rockNum, chamber.count)
            }
        }
    }
    return chamber.count + skippedHeight
}

let jets = Array(readText().utf8)

let part1Res = towerHeight(jets, 2022)
let part2Res = towerHeight(jets, 1000000000000)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
