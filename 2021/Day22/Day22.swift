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

// Every integer in the text, with its sign
func findNumbers(_ text: String) -> [Int] {
    let chars = Array(text.utf8)
    let minus = UInt8(ascii: "-")
    let isDigit: (UInt8) -> Bool = { $0 >= 48 && $0 <= 57 }
    var numbers: [Int] = []
    var i = 0
    while i < chars.count {
        let negative = chars[i] == minus && i + 1 < chars.count && isDigit(chars[i + 1])
        if negative || isDigit(chars[i]) {
            let start = i
            i += 1
            while i < chars.count && isDigit(chars[i]) { i += 1 }
            numbers.append(Int(String(decoding: chars[start..<i], as: UTF8.self))!)
        } else {
            i += 1
        }
    }
    return numbers
}

struct Cuboid {
    let x1: Int, x2: Int, y1: Int, y2: Int, z1: Int, z2: Int
    let sign: Int

    var volume: Int {
        return sign * (x2 - x1 + 1) * (y2 - y1 + 1) * (z2 - z1 + 1)
    }

    var isSmall: Bool {
        return x1 >= -50 && x2 <= 50 && y1 >= -50 && y2 <= 50 && z1 >= -50 && z2 <= 50
    }

    // The overlap with other, with the opposite sign of this one, or nil if they don't touch
    func overlap(_ other: Cuboid) -> Cuboid? {
        let common = Cuboid(
            x1: max(x1, other.x1), x2: min(x2, other.x2),
            y1: max(y1, other.y1), y2: min(y2, other.y2),
            z1: max(z1, other.z1), z2: min(z2, other.z2),
            sign: -sign
        )
        if common.x1 > common.x2 || common.y1 > common.y2 || common.z1 > common.z2 { return nil }
        return common
    }
}

func reboot(_ fileContent: [String], onlySmall: Bool) -> Int {
    // Every step cancels what it overlaps by adding the overlap with the opposite sign.
    // The cubes that are on is then the sum of all the signed volumes.
    var cuboids: [Cuboid] = []
    for line in fileContent {
        let n = findNumbers(line)
        let step = Cuboid(x1: n[0], x2: n[1], y1: n[2], y2: n[3], z1: n[4], z2: n[5], sign: 1)
        if onlySmall && !step.isSmall { continue }

        var added = cuboids.compactMap { $0.overlap(step) }
        if line.hasPrefix("on") { added.append(step) }
        cuboids += added
    }
    return cuboids.reduce(0) { $0 + $1.volume }
}

let fileContent = readLines()

let part1Res = reboot(fileContent, onlySmall: true)
let part2Res = reboot(fileContent, onlySmall: false)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
