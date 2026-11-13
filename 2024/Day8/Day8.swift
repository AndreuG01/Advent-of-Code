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

let fileContent = readLines().map { Array($0.utf8) }

let maxX = fileContent.count - 1
let maxY = fileContent[0].count - 1

func inBounds(_ x: Int, _ y: Int) -> Bool {
    return x >= 0 && x <= maxX && y >= 0 && y <= maxY
}

func cell(_ x: Int, _ y: Int) -> Int {
    return x * (maxY + 1) + y
}

var antennas: [UInt8: [(Int, Int)]] = [:]
for (x, line) in fileContent.enumerated() {
    for (y, character) in line.enumerated() where character != UInt8(ascii: ".") {
        antennas[character, default: []].append((x, y))
    }
}

let numGenerate = fileContent.count
var antinodes1 = Set<Int>()
var antinodes2 = Set<Int>()
for vals in antennas.values {
    for i in 0..<vals.count {
        for j in (i + 1)..<max(i + 1, vals.count) {
            let (x1, y1) = vals[i]
            let (x2, y2) = vals[j]
            let offsetX = x2 - x1
            let offsetY = y2 - y1

            for (x, y) in [(x1 - offsetX, y1 - offsetY), (x2 + offsetX, y2 + offsetY)] where inBounds(x, y) {
                antinodes1.insert(cell(x, y))
            }

            for t in 0..<numGenerate {
                for (x, y) in [(x1 - offsetX * t, y1 - offsetY * t), (x2 + offsetX * t, y2 + offsetY * t)] where inBounds(x, y) {
                    antinodes2.insert(cell(x, y))
                }
            }
        }
    }
}

print("Part 1 res: \(antinodes1.count)")
print("Part 2 res: \(antinodes2.count)")
