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

let modulus = 20201227
let keys = readLines().map { Int($0)! }
let cardKey = keys[0]
let doorKey = keys[1]

// The card's loop size is how many times 7 has to be transformed to get its key.
// The door's key is transformed at the same time, so it ends as the encryption key
var value = 1
var part1Res = 1
while value != cardKey {
    value = value * 7 % modulus
    part1Res = part1Res * doorKey % modulus
}
let part2Res = 0

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
