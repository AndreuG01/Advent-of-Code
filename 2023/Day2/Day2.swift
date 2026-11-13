import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

let maxBalls = ["red": 12, "green": 13, "blue": 14]

var part1Res = 0
var part2Res = 0

for line in readLines() {
    let splitLine = line.split(separator: ":").map(String.init)
    let gameId = Int(splitLine[0].dropFirst("Game ".count))!

    var most = ["red": 0, "green": 0, "blue": 0]
    var valid = true
    for items in splitLine[1].split(whereSeparator: { $0 == ";" || $0 == "," }) {
        let ballColors = items.split(separator: " ").map(String.init)
        let numBalls = Int(ballColors[0])!
        let color = ballColors[1]
        most[color] = max(most[color]!, numBalls)
        if numBalls > maxBalls[color]! { valid = false }
    }

    if valid { part1Res += gameId }
    part2Res += most["blue"]! * most["green"]! * most["red"]!
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
