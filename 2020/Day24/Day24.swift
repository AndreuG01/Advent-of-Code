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

// Hexagons fit in a normal grid if ne and sw are diagonals of it
let directions = ["e": (1, 0), "w": (-1, 0), "ne": (1, -1), "nw": (0, -1), "se": (0, 1), "sw": (-1, 1)]

// Each tile is stored as one number, so it can go in a Set
let width = 1024

func key(_ x: Int, _ y: Int) -> Int {
    return (x + width / 2) * width + y + width / 2
}

func findTile(_ line: String) -> Int {
    let chars = Array(line)
    var x = 0
    var y = 0
    var i = 0
    while i < chars.count {
        // n and s always go with the next letter
        let size = chars[i] == "n" || chars[i] == "s" ? 2 : 1
        let step = directions[String(chars[i..<(i + size)])]!
        x += step.0
        y += step.1
        i += size
    }
    return key(x, y)
}

var black = Set<Int>()
for line in readLines() {
    let tile = findTile(line)
    if black.remove(tile) == nil {  // flips the tile
        black.insert(tile)
    }
}

let part1Res = black.count

// Part 2: only the black tiles are stored, and each one adds 1 to its neighbours
let offsets = directions.values.map { $0.0 * width + $0.1 }
for _ in 0..<100 {
    var counts: [Int: Int] = [:]
    for tile in black {
        for offset in offsets {
            counts[tile + offset, default: 0] += 1
        }
    }
    var newBlack = Set<Int>()
    for (tile, count) in counts where count == 2 || (count == 1 && black.contains(tile)) {
        newBlack.insert(tile)
    }
    black = newBlack
}
let part2Res = black.count

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
