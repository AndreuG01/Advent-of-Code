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

func firstTime(_ discs: [(Int, Int)]) -> Int {
    var time = 0
    var step = 1
    for (i, (positions, start)) in discs.enumerated() {
        // The capsule reaches disc i at time + i + 1. Moving by the product of the
        // sizes of the discs already solved keeps those at position 0
        while (start + time + i + 1) % positions != 0 {
            time += step
        }
        step *= positions
    }
    return time
}

let fileContent = readLines()

var discs: [(Int, Int)] = []
for line in fileContent {
    // e.g. "Disc #1 has 5 positions; at time=0, it is at position 4."
    let parts = words(line)
    discs.append((Int(parts[3])!, Int(parts[11].dropLast())!))
}

print("Part 1 res: \(firstTime(discs))")
print("Part 2 res: \(firstTime(discs + [(11, 0)]))")
