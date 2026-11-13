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

// Each cube is stored as one number, with a coordinate every 6 bits,
// so moving to a neighbour is just adding a number. The cubes never go
// further than 6 from the input, so the coordinates fit
let base = 64
let centre = 16
let lines = readLines().map { Array($0) }

func power(_ exponent: Int) -> Int {
    return (0..<exponent).reduce(1) { res, _ in res * base }
}

func boot(_ dimensions: Int) -> Int {
    // Only the active cubes are stored, because the grid is infinite
    let zWCentre = (2..<dimensions).reduce(0) { $0 + centre * power($1) }
    var active = Set<Int>()
    for (y, line) in lines.enumerated() {
        for (x, char) in line.enumerated() where char == "#" {
            active.insert(x + centre + (y + centre) * base + zWCentre)
        }
    }

    var offsets = [0]
    for i in 0..<dimensions {
        offsets = offsets.flatMap { offset in [-1, 0, 1].map { offset + $0 * power(i) } }
    }
    offsets.removeAll { $0 == 0 }

    for _ in 0..<6 {
        // Every active cube adds 1 to all its neighbours
        var counts: [Int: Int] = [:]
        for cube in active {
            for offset in offsets {
                counts[cube + offset, default: 0] += 1
            }
        }
        var newActive = Set<Int>()
        for (cube, count) in counts where count == 3 || (count == 2 && active.contains(cube)) {
            newActive.insert(cube)
        }
        active = newActive
    }

    return active.count
}

print("Part 1 res: \(boot(3))")
print("Part 2 res: \(boot(4))")
