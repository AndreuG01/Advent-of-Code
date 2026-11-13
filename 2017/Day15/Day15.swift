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

let factorA = 16807
let factorB = 48271
let divisor = 2147483647
let lowBits = 0xFFFF

func judge(_ startA: Int, _ startB: Int, _ pairs: Int, _ multipleA: Int, _ multipleB: Int) -> Int {
    var a = startA
    var b = startB
    var matches = 0
    for _ in 0..<pairs {
        repeat { a = a * factorA % divisor } while a % multipleA != 0
        repeat { b = b * factorB % divisor } while b % multipleB != 0
        if a & lowBits == b & lowBits {
            matches += 1
        }
    }
    return matches
}

let starts = readLines().map { Int(words($0).last!)! }

let part1Res = judge(starts[0], starts[1], 40_000_000, 1, 1)
// Part 2: each generator only hands over multiples of 4 and 8
let part2Res = judge(starts[0], starts[1], 5_000_000, 4, 8)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
