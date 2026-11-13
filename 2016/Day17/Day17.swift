import CryptoKit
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

let fileContent = readText()

var part1Res = ""
var part2Res = 0

let moves: [(Character, Int, Int)] = [("U", 0, -1), ("D", 0, 1), ("L", -1, 0), ("R", 1, 0)]

// Breadth first: the first path to arrive is the shortest one, and every path
// has to be followed to its end to find the longest
var queue = [(0, 0, "")]
var head = 0
while head < queue.count {
    let (x, y, path) = queue[head]
    head += 1
    if x == 3 && y == 3 {
        if part1Res.isEmpty {
            part1Res = path
        }
        part2Res = path.count  // paths come out from shorter to longer
        continue  // the path ends as soon as it reaches the vault
    }

    let digest = Array(Insecure.MD5.hash(data: Data((fileContent + path).utf8)))
    for (i, (name, dx, dy)) in moves.enumerated() {
        // The first four hex digits are the doors, two in each byte
        let door = i % 2 == 0 ? digest[i / 2] >> 4 : digest[i / 2] & 15
        let newX = x + dx
        let newY = y + dy
        if newX >= 0 && newX < 4 && newY >= 0 && newY < 4 && door > 10 {
            queue.append((newX, newY, path + String(name)))
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
