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

func findMarker(_ s: [Character], _ size: Int) -> Int {
    for i in 0..<(s.count - size) {
        if Set(s[i..<(i + size)]).count == size { return i + size }
    }
    return 0
}

let fileContent = readLines()

// The example has several signals, one per line
for line in fileContent {
    print("Part 1 res: \(findMarker(Array(line), 4))")
    print("Part 2 res: \(findMarker(Array(line), 14))")
}
