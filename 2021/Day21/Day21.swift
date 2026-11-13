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

// How many of the 27 ways of rolling three times give each total, starting at total 3
let ROLL_WAYS = [1, 3, 6, 7, 6, 3, 1]

var cache: [[Int]: (Int, Int)] = [:]

// Returns the universes won by (the player about to move, the other player)
func countWins(_ position: Int, _ score: Int, _ otherPosition: Int, _ otherScore: Int) -> (Int, Int) {
    let key = [position, score, otherPosition, otherScore]
    if let cached = cache[key] { return cached }

    var wins = 0
    var otherWins = 0
    for (i, ways) in ROLL_WAYS.enumerated() {
        let newPosition = (position + i + 3) % 10
        let newScore = score + newPosition + 1
        if newScore >= 21 {
            wins += ways
        } else {
            let (nextOther, nextWins) = countWins(otherPosition, otherScore, newPosition, newScore)
            wins += ways * nextWins
            otherWins += ways * nextOther
        }
    }
    cache[key] = (wins, otherWins)
    return (wins, otherWins)
}

// From 0 to 9, so it can wrap with %
let start = readLines().map { Int($0.components(separatedBy: ": ")[1])! - 1 }

var positions = start
var scores = [0, 0]
var rolls = 0
var player = 0
var part1Res = 0
while true {
    var total = 0
    for _ in 0..<3 {
        total += rolls % 100 + 1
        rolls += 1
    }
    positions[player] = (positions[player] + total) % 10
    scores[player] += positions[player] + 1
    if scores[player] >= 1000 {
        part1Res = scores[1 - player] * rolls
        break
    }
    player = 1 - player
}

let wins = countWins(start[0], 0, start[1], 0)
let part2Res = max(wins.0, wins.1)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
