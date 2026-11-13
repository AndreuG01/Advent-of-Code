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

let prune = 16777216

func nextSecret(_ start: Int) -> Int {
    var secret = start
    secret = (secret ^ (secret * 64)) % prune
    secret = (secret ^ (secret / 32)) % prune
    secret = (secret ^ (secret * 2048)) % prune
    return secret
}

let fileContent = readLines()

// The price is the last digit of each secret. For every buyer note the
// price the first time each sequence of four changes appears (that is when
// the monkey would sell), and add it to that sequence's total. Each change
// is between -9 and 9, so a sequence fits in a number in base 19.
let sequences = 19 * 19 * 19 * 19
var bananas = Array(repeating: 0, count: sequences)
var seen = Array(repeating: -1, count: sequences)

var part1Res = 0
for (buyer, line) in fileContent.enumerated() {
    var secret = Int(line)!
    var sequence = 0
    for i in 1...2000 {
        let next = nextSecret(secret)
        let change = next % 10 - secret % 10
        sequence = (sequence * 19 + change + 9) % sequences
        secret = next
        if i >= 4 && seen[sequence] != buyer {
            seen[sequence] = buyer
            bananas[sequence] += secret % 10
        }
    }
    part1Res += secret
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(bananas.max()!)")
