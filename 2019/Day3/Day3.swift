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

struct Point: Hashable {
    let x: Int
    let y: Int
}

func wirePoints(_ path: String) -> [Point: Int] {
    // points[point] = the steps needed to reach that point for the first time
    var points: [Point: Int] = [:]
    var x = 0, y = 0, steps = 0
    for movement in path.split(separator: ",") {
        let direction = movement.first!
        let dx = direction == "R" ? 1 : direction == "L" ? -1 : 0
        let dy = direction == "U" ? 1 : direction == "D" ? -1 : 0
        for _ in 0..<Int(movement.dropFirst())! {
            x += dx
            y += dy
            steps += 1
            let point = Point(x: x, y: y)
            if points[point] == nil {
                points[point] = steps
            }
        }
    }
    return points
}

let fileContent = readLines()
let first = wirePoints(fileContent[0])
let second = wirePoints(fileContent[1])

var part1Res = Int.max
var part2Res = Int.max
for (point, steps) in first {
    if let other = second[point] {
        part1Res = min(part1Res, abs(point.x) + abs(point.y))
        part2Res = min(part2Res, steps + other)
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
