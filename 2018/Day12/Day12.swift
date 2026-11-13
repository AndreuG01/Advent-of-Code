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

let lines = readLines()
let initial = Array(lines[0].split(separator: " ")[2])

// Only the rules that grow a plant matter
var rules: Set<String> = []
for line in lines[2...] {
    let parts = line.split(separator: " ").map(String.init)
    if parts[2] == "#" { rules.insert(parts[0]) }
}

func nextGeneration(_ pots: Set<Int>) -> Set<Int> {
    var newPots: Set<Int> = []
    for pot in (pots.min()! - 2)...(pots.max()! + 2) {
        let pattern = String((-2...2).map { pots.contains(pot + $0) ? "#" : "." as Character })
        if rules.contains(pattern) { newPots.insert(pot) }
    }
    return newPots
}

// The plants without their position
func shape(_ pots: Set<Int>) -> [Int] {
    let first = pots.min()!
    return pots.map { $0 - first }.sorted()
}

var pots: Set<Int> = []
for (i, pot) in initial.enumerated() where pot == "#" { pots.insert(i) }
let generations = 50000000000

var part1Res = 0
var part2Res = 0
var generation = 0
while true {
    let newPots = nextGeneration(pots)
    generation += 1

    let total = newPots.reduce(0, +)
    if generation == 20 { part1Res = total }

    // Once the shape stops changing it only slides sideways every generation
    if generation > 20 && shape(newPots) == shape(pots) {
        let shift = newPots.min()! - pots.min()!
        part2Res = total + (generations - generation) * shift * newPots.count
        break
    }
    pots = newPots
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
