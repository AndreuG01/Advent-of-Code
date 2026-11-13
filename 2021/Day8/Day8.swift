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

func matches(_ string: String, _ other: String) -> Int {
    return other.filter { string.contains($0) }.count
}

// The first signal that passes the check, removed from the list
func takeSignal(_ signals: inout [String], _ other: String, _ check: (Int) -> Bool) -> String {
    let position = signals.firstIndex { check(matches($0, other)) }!
    return signals.remove(at: position)
}

func sortString(_ string: String) -> String {
    return String(string.sorted())
}

var part1Res = 0
var part2Res = 0

for line in readLines() {
    let parts = line.components(separatedBy: " | ")
    let output = words(parts[1])

    part1Res += output.filter { [2, 3, 4, 7].contains($0.count) }.count

    var numbers = [String](repeating: "", count: 10)
    var fiveLengthList: [String] = []
    var sixLengthList: [String] = []
    for signal in words(parts[0]) {
        switch signal.count {
        case 2: numbers[1] = signal
        case 4: numbers[4] = signal
        case 3: numbers[7] = signal
        case 7: numbers[8] = signal
        case 5: fiveLengthList.append(signal)
        default: sixLengthList.append(signal)
        }
    }

    // Given a 1 and 2, 3, 5, only the 3 has both segments of the 1
    numbers[3] = takeSignal(&fiveLengthList, numbers[1]) { $0 == 2 }
    // Given a 4 and 2, 5, the 5 has 3 of its segments
    numbers[5] = takeSignal(&fiveLengthList, numbers[4]) { $0 == 3 }
    // The remaining number is the 2
    numbers[2] = fiveLengthList[0]
    // Given a 7 and 0, 6, 9, only the 6 doesn't have its 3 segments
    numbers[6] = takeSignal(&sixLengthList, numbers[7]) { $0 != 3 }
    // Given a 4 and 0, 9, the 9 has its 4 segments
    numbers[9] = takeSignal(&sixLengthList, numbers[4]) { $0 == 4 }
    // The remaining number is the 0
    numbers[0] = sixLengthList[0]

    var sortedNumbers: [String: Int] = [:]
    for (i, signal) in numbers.enumerated() {
        sortedNumbers[sortString(signal)] = i
    }
    part2Res += output.reduce(0) { $0 * 10 + sortedNumbers[sortString($1)]! }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
