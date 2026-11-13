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

// The 16 dense numbers of a knot hash
func knotHash(_ text: String) -> [Int] {
    let lengths = text.utf8.map { Int($0) } + [17, 31, 73, 47, 23]
    var marks = Array(0..<256)
    var position = 0
    var skip = 0
    for _ in 0..<64 {
        for length in lengths {
            for i in 0..<(length / 2) {
                marks.swapAt((position + i) % 256, (position + length - 1 - i) % 256)
            }
            position = (position + length + skip) % 256
            skip += 1
        }
    }
    return stride(from: 0, to: 256, by: 16).map { marks[$0..<($0 + 16)].reduce(0, ^) }
}

func countRegions(_ rows: [[Bool]]) -> Int {
    var regions = 0
    // Every used square that is still unseen starts a new region
    var seen = [[Bool]](repeating: [Bool](repeating: false, count: 128), count: 128)
    for row in 0..<128 {
        for col in 0..<128 where rows[row][col] && !seen[row][col] {
            regions += 1
            seen[row][col] = true
            var pending = [(row, col)]
            while let (r, c) = pending.popLast() {
                for (nextR, nextC) in [(r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)] {
                    if nextR < 0 || nextR >= 128 || nextC < 0 || nextC >= 128 { continue }
                    if rows[nextR][nextC] && !seen[nextR][nextC] {
                        seen[nextR][nextC] = true
                        pending.append((nextR, nextC))
                    }
                }
            }
        }
    }
    return regions
}

let key = readText()

var rows: [[Bool]] = []
for row in 0..<128 {
    var bits: [Bool] = []
    for dense in knotHash("\(key)-\(row)") {
        for bit in stride(from: 7, through: 0, by: -1) {
            bits.append(dense >> bit & 1 == 1)
        }
    }
    rows.append(bits)
}

let part1Res = rows.reduce(0) { $0 + $1.filter { $0 }.count }
let part2Res = countRegions(rows)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
