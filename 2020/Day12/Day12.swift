import Foundation

func readText() -> String {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

let moves: [Character: (Int, Int)] = ["N": (0, 1), "S": (0, -1), "E": (1, 0), "W": (-1, 0)]

let instructions: [(Character, Int)] = readLines().map { ($0.first!, Int($0.dropFirst())!) }

func turnRight(_ start: (Int, Int), _ degrees: Int) -> (Int, Int) {
    var (x, y) = start
    for _ in 0..<(degrees / 90) {
        (x, y) = (y, -x)
    }
    return (x, y)
}

// Part 1: (dX, dY) is the direction the ship is facing
var x = 0
var y = 0
var direction = (1, 0)
for (action, value) in instructions {
    if let move = moves[action] {
        x += move.0 * value
        y += move.1 * value
    } else if action == "F" {
        x += direction.0 * value
        y += direction.1 * value
    } else {
        direction = turnRight(direction, action == "R" ? value : 360 - value)
    }
}
let part1Res = abs(x) + abs(y)

// Part 2: the same, but N, S, E and W move the waypoint
x = 0
y = 0
var waypoint = (10, 1)
for (action, value) in instructions {
    if let move = moves[action] {
        waypoint.0 += move.0 * value
        waypoint.1 += move.1 * value
    } else if action == "F" {
        x += waypoint.0 * value
        y += waypoint.1 * value
    } else {
        waypoint = turnRight(waypoint, action == "R" ? value : 360 - value)
    }
}
let part2Res = abs(x) + abs(y)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
