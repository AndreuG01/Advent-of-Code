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

// Evaluates from pos to the closing parenthesis.
// Returns the value and the position after it.
// With additionFirst, the sums are kept in value and multiplied at the end
func evaluate(_ tokens: [Character], _ start: Int, _ additionFirst: Bool) -> (Int, Int) {
    var product = 1
    var (value, pos) = operand(tokens, start, additionFirst)
    while pos < tokens.count && tokens[pos] != ")" {
        let (right, nextPos) = operand(tokens, pos + 1, additionFirst)
        if tokens[pos] == "+" {
            value += right
        } else if additionFirst {
            product *= value
            value = right
        } else {
            value *= right
        }
        pos = nextPos
    }
    return (product * value, pos)
}

func operand(_ tokens: [Character], _ pos: Int, _ additionFirst: Bool) -> (Int, Int) {
    if tokens[pos] == "(" {
        let (value, next) = evaluate(tokens, pos + 1, additionFirst)
        return (value, next + 1)  // skip the ")"
    }
    return (tokens[pos].wholeNumberValue!, pos + 1)
}

var part1Res = 0
var part2Res = 0

for line in readLines() {
    // All the numbers have one digit, so each character is a token
    let tokens = line.filter { $0 != " " }.map { $0 }
    part1Res += evaluate(tokens, 0, false).0
    part2Res += evaluate(tokens, 0, true).0
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
