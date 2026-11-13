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

func caught(_ depth: Int, _ scanRange: Int, _ delay: Int) -> Bool {
    // A scanner is back at the top every 2 * (range - 1) picoseconds
    return (depth + delay) % (2 * (scanRange - 1)) == 0
}

func safeDelay(_ layers: [(Int, Int)]) -> Int {
    var delay = 0
    while layers.contains(where: { caught($0.0, $0.1, delay) }) {
        delay += 1
    }
    return delay
}

let layers = readLines().map { line -> (Int, Int) in
    let parts = words(line.replacingOccurrences(of: ":", with: ""))
    return (Int(parts[0])!, Int(parts[1])!)
}

var part1Res = 0
for (depth, scanRange) in layers where caught(depth, scanRange, 0) {
    part1Res += depth * scanRange
}

let part2Res = safeDelay(layers)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
