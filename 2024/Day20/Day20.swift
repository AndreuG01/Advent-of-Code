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
let rows = fileContent.count
let cols = fileContent[0].count

var startPos = (0, 0)
var endPos = (0, 0)
for (x, line) in fileContent.enumerated() {
    for (y, char) in line.enumerated() {
        if char == UInt8(ascii: "S") {
            startPos = (x, y)
        } else if char == UInt8(ascii: "E") {
            endPos = (x, y)
        }
    }
}

// There is a single path from S to E, so walk it and store how many
// picoseconds it takes to reach every tile of the track
var distance = Array(repeating: Array(repeating: -1, count: cols), count: rows)
distance[startPos.0][startPos.1] = 0
var track = [startPos]
var current = startPos
while current != endPos {
    let (x, y) = current
    for (nx, ny) in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)] {
        if fileContent[nx][ny] != UInt8(ascii: "#") && distance[nx][ny] < 0 {
            distance[nx][ny] = track.count
            track.append((nx, ny))
            current = (nx, ny)
            break
        }
    }
}

// How many cheats of at most maxCheat moves save at least 100 picoseconds
func cheatSavings(_ maxCheat: Int) -> Int {
    var res = 0
    // A cheat goes in a straight line through walls from one track tile to
    // another one at most maxCheat moves away (Manhattan distance). It saves
    // the part of the track it skips minus the moves the cheat itself takes.
    for (x, y) in track {
        for dx in -maxCheat...maxCheat {
            let rest = maxCheat - abs(dx)
            for dy in -rest...rest {
                let tx = x + dx
                let ty = y + dy
                if tx < 0 || tx >= rows || ty < 0 || ty >= cols || distance[tx][ty] < 0 { continue }
                if distance[tx][ty] - distance[x][y] - abs(dx) - abs(dy) >= 100 { res += 1 }
            }
        }
    }
    return res
}

print("Part 1 res: \(cheatSavings(2))")
// Part 2: cheats can now last up to 20 picoseconds
print("Part 2 res: \(cheatSavings(20))")
