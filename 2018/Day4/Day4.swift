import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readText() -> String {
    let text = try! String(contentsOfFile: inputPath(), encoding: .utf8)
    var end = text.endIndex
    while end > text.startIndex && text[text.index(before: end)].isWhitespace {
        end = text.index(before: end)
    }
    return String(text[..<end])
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

// Every integer in a line, with its sign when it has one
func numbersIn(_ line: String) -> [Int] {
    let chars = Array(line.utf8)
    var numbers: [Int] = []
    var i = 0
    func isDigit(_ c: UInt8) -> Bool { return c >= 48 && c <= 57 }
    while i < chars.count {
        let negative = chars[i] == 45 && i + 1 < chars.count && isDigit(chars[i + 1])
        if isDigit(chars[i]) || negative {
            var end = i + (negative ? 1 : 0)
            var value = 0
            while end < chars.count && isDigit(chars[end]) {
                value = value * 10 + Int(chars[end]) - 48
                end += 1
            }
            numbers.append(negative ? -value : value)
            i = end
        } else {
            i += 1
        }
    }
    return numbers
}

// The timestamps sort as plain text, so sorting the lines puts them in order
let lines = readLines().sorted()

// asleep[guard][minute] = how many days the guard slept during that minute
var asleep: [Int: [Int]] = [:]
var currentGuard = 0
var fellAsleep = 0
for line in lines {
    let chars = Array(line)
    let minute = Int(String(chars[15...16]))!
    if line.contains("Guard") {
        currentGuard = numbersIn(String(chars[18...]))[0]
        if asleep[currentGuard] == nil { asleep[currentGuard] = [Int](repeating: 0, count: 60) }
    } else if line.contains("falls asleep") {
        fellAsleep = minute
    } else {
        for m in fellAsleep..<minute {
            asleep[currentGuard]![m] += 1
        }
    }
}

func favouriteMinute(_ guardId: Int) -> Int {
    let minutes = asleep[guardId]!
    return minutes.firstIndex(of: minutes.max()!)!
}

let guards = asleep.keys.sorted()

// Strategy 1: the guard who sleeps the most, and their favourite minute
let sleepiest = guards.max { asleep[$0]!.reduce(0, +) < asleep[$1]!.reduce(0, +) }!
let part1Res = sleepiest * favouriteMinute(sleepiest)

// Strategy 2: the guard who sleeps the most on the same minute
let steadiest = guards.max { asleep[$0]!.max()! < asleep[$1]!.max()! }!
let part2Res = steadiest * favouriteMinute(steadiest)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
