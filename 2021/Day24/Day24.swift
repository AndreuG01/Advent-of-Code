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

let BLOCK_LENGTH = 18
let NUM_DIGITS = 14

// The program is 14 almost equal blocks, one per digit, that use z as a stack of base 26 numbers.
// Blocks with "div z 1" push digit + C. Blocks with "div z 26" pop it, and z only ends at 0 if
// every one of them finds digit = previous digit + C + B, with B from "add x B" and C from "add y C".
func findModelNumber(_ lines: [String], largest: Bool) -> String {
    var digits = [Int](repeating: 0, count: NUM_DIGITS)
    var stack: [(Int, Int)] = []
    for i in 0..<NUM_DIGITS {
        let divide = Int(words(lines[i * BLOCK_LENGTH + 4])[2])!
        let b = Int(words(lines[i * BLOCK_LENGTH + 5])[2])!
        let c = Int(words(lines[i * BLOCK_LENGTH + 15])[2])!
        if divide == 1 {
            stack.append((i, c))
        } else {
            let (previous, previousC) = stack.removeLast()
            let difference = previousC + b  // digits[i] = digits[previous] + difference
            digits[previous] = largest ? min(9, 9 - difference) : max(1, 1 - difference)
            digits[i] = digits[previous] + difference
        }
    }
    return digits.map { String($0) }.joined()
}

let fileContent = readLines()

let part1Res = findModelNumber(fileContent, largest: true)
let part2Res = findModelNumber(fileContent, largest: false)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
