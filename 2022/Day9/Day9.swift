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

struct Position: Hashable {
    var x = 0
    var y = 0
}

// Moves tail one step towards head, if they are no longer touching
func follow(_ head: Position, _ tail: inout Position) {
    let dx = head.x - tail.x
    let dy = head.y - tail.y
    if abs(dx) > 1 || abs(dy) > 1 {
        tail.x += dx.signum()
        tail.y += dy.signum()
    }
}

func simulate(_ moves: [(String, Int)], _ numKnots: Int) -> Int {
    var positions = [Position](repeating: Position(), count: numKnots)
    var tailPos: Set<Position> = [Position()]

    for (direction, steps) in moves {
        for _ in 0..<steps {
            if direction == "U" {
                positions[0].y += 1
            } else if direction == "D" {
                positions[0].y -= 1
            } else if direction == "R" {
                positions[0].x += 1
            } else {
                positions[0].x -= 1
            }

            for j in 1..<numKnots {
                follow(positions[j - 1], &positions[j])
            }
            tailPos.insert(positions[numKnots - 1])
        }
    }
    return tailPos.count
}

let moves = readLines().map { line -> (String, Int) in
    let parts = words(line)
    return (parts[0], Int(parts[1])!)
}

let part1Res = simulate(moves, 2)
let part2Res = simulate(moves, 10)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
