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

// The letters found walking from (i, j) in the direction (di, dj), or "" if it leaves the grid
func wordAt(_ i: Int, _ j: Int, _ di: Int, _ dj: Int, _ length: Int) -> [UInt8] {
    var word: [UInt8] = []
    for tmp in 0..<length {
        let x = i + di * tmp
        let y = j + dj * tmp
        if x < 0 || y < 0 || x >= fileContent.count || y >= fileContent[0].count { return [] }
        word.append(fileContent[x][y])
    }
    return word
}

func part1() -> Int {
    let directions = [(0, 1), (0, -1), (1, 0), (-1, 0), (1, 1), (1, -1), (-1, 1), (-1, -1)]
    let xmas = Array("XMAS".utf8)
    var res = 0
    for i in 0..<fileContent.count {
        for j in 0..<fileContent[0].count {
            for (di, dj) in directions where wordAt(i, j, di, dj, 4) == xmas {
                res += 1
            }
        }
    }
    return res
}

func part2() -> Int {
    let mas = Array("MAS".utf8)
    let sam = Array("SAM".utf8)
    var res = 0
    for i in 1..<(fileContent.count - 1) {
        for j in 1..<(fileContent[0].count - 1) {
            // Both diagonals through the middle A have to read MAS or SAM
            let first = wordAt(i - 1, j - 1, 1, 1, 3)
            let second = wordAt(i - 1, j + 1, 1, -1, 3)
            if (first == mas || first == sam) && (second == mas || second == sam) { res += 1 }
        }
    }
    return res
}

print("Part 1 res: \(part1())")
print("Part 2 res: \(part2())")
