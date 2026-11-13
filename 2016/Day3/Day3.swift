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

func isTriangle(_ sides: [Int]) -> Bool {
    let sorted = sides.sorted()
    return sorted[0] + sorted[1] > sorted[2]
}

let fileContent = readLines()

let rows = fileContent.map { words($0).map { Int($0)! } }

let part1Res = rows.filter { isTriangle($0) }.count

// Part 2: every three rows hold three triangles, one per column
var part2Res = 0
for i in stride(from: 0, to: rows.count - 2, by: 3) {
    for col in 0..<3 where isTriangle([rows[i][col], rows[i + 1][col], rows[i + 2][col]]) {
        part2Res += 1
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
