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

func captcha(_ digits: [UInt8], _ distance: Int) -> Int {
    var total = 0
    for i in 0..<digits.count where digits[i] == digits[(i + distance) % digits.count] {  // the list is circular
        total += Int(digits[i]) - 48
    }
    return total
}

let digits = Array(readText().utf8)

let part1Res = captcha(digits, 1)
let part2Res = captcha(digits, digits.count / 2)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
