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

// requirements[step] = the steps that must finish before it
var requirements: [String: Set<String>] = [:]
var steps: Set<String> = []
for line in readLines() {
    let words = line.split(separator: " ").map(String.init)
    let (before, after) = (words[1], words[7])
    requirements[after, default: []].insert(before)
    steps.insert(before)
    steps.insert(after)
}

func available(_ done: Set<String>, _ started: Set<String>) -> [String] {
    return steps.filter { !started.contains($0) && (requirements[$0] ?? []).isSubset(of: done) }.sorted()
}

var order: [String] = []
while order.count < steps.count {
    order.append(available(Set(order), Set(order))[0])
}
let part1Res = order.joined()

// The example has fewer workers and shorter steps than the real input
let example = inputPath().contains("example")
let workers = example ? 2 : 5
let baseTime = example ? 0 : 60

var done: Set<String> = []
var started: Set<String> = []
var running: [String: Int] = [:]  // step -> second it ends
var second = 0
while done.count < steps.count {
    for step in available(done, started) where running.count < workers {
        running[step] = second + baseTime + Int(step.utf8.first!) - 65 + 1
        started.insert(step)
    }

    // Jump to the moment the next step ends
    second = running.values.min()!
    for (step, end) in running where end == second {
        running[step] = nil
        done.insert(step)
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(second)")
