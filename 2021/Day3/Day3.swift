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

func countZeroFreq(_ numbers: [[Character]]) -> [Int] {
    return (0..<numbers[0].count).map { i in numbers.filter { $0[i] == "0" }.count }
}

func findRating(_ fileContent: [[Character]], mostCommon: Bool) -> Int {
    var numbers = fileContent
    var idxToCompare = 0
    while numbers.count != 1 {
        // Every time that we remove elements, we have to recalculate the frequencies
        let zerosWin = countZeroFreq(numbers)[idxToCompare] > numbers.count / 2
        let keep: Character = zerosWin == mostCommon ? "0" : "1"
        numbers = numbers.filter { $0[idxToCompare] == keep }
        idxToCompare += 1
    }
    return Int(String(numbers[0]), radix: 2)!
}

let fileContent = readLines().map { Array($0) }

var gammaRate = ""
var epsilonRate = ""
for zeros in countZeroFreq(fileContent) {
    if zeros > fileContent.count / 2 {
        gammaRate += "0"
        epsilonRate += "1"
    } else {
        gammaRate += "1"
        epsilonRate += "0"
    }
}

let part1Res = Int(gammaRate, radix: 2)! * Int(epsilonRate, radix: 2)!
let part2Res = findRating(fileContent, mostCommon: true) * findRating(fileContent, mostCommon: false)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
