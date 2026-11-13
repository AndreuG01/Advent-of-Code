import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readRaw() -> String {
    return try! String(contentsOfFile: inputPath(), encoding: .utf8)
}

func readText() -> String {
    return readRaw().trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

func snafuToDecimal(_ snafu: String) -> Int {
    var number = 0
    for char in snafu {
        let digit = char == "=" ? -2 : char == "-" ? -1 : char.wholeNumberValue!
        number = number * 5 + digit
    }
    return number
}

func decimalToSnafu(_ start: Int) -> String {
    var number = start
    var snafu = ""
    while number > 0 {
        // The digits go from -2 to 2, so shift by 2 to use a normal base 5 digit
        let digit = (number + 2) % 5
        snafu = String(Array("=-012")[digit]) + snafu
        number = (number + 2) / 5
    }
    return snafu
}

let total = readLines().reduce(0) { $0 + snafuToDecimal($1) }

let part1Res = decimalToSnafu(total)
let part2Res = 0  // Day 25 has no puzzle for part 2

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
