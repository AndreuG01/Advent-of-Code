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

// A number is stored as its regular numbers in order, each as (value, depth)
typealias Number = [(value: Int, depth: Int)]

func parseNumber(_ line: String) -> Number {
    var number: Number = []
    var depth = 0
    for char in line {
        if char == "[" {
            depth += 1
        } else if char == "]" {
            depth -= 1
        } else if char != "," {
            number.append((char.wholeNumberValue!, depth))
        }
    }
    return number
}

func explode(_ number: inout Number) -> Bool {
    for i in 0..<(number.count - 1) where number[i].depth > 4 {
        let left = number[i].value
        let right = number[i + 1].value
        if i > 0 { number[i - 1].value += left }
        if i + 2 < number.count { number[i + 2].value += right }
        number.remove(at: i + 1)
        number[i] = (0, 4)
        return true
    }
    return false
}

func split(_ number: inout Number) -> Bool {
    for i in 0..<number.count where number[i].value >= 10 {
        let (value, depth) = number[i]
        number[i] = (value / 2, depth + 1)
        number.insert((value - value / 2, depth + 1), at: i + 1)
        return true
    }
    return false
}

func add(_ first: Number, _ second: Number) -> Number {
    var number: Number = (first + second).map { ($0.value, $0.depth + 1) }
    // Explodes always go first, splits only when there is nothing to explode
    while explode(&number) || split(&number) {}
    return number
}

func magnitude(_ original: Number) -> Int {
    var number = original
    while number.count > 1 {
        // The deepest numbers always come in pairs
        let deepest = number.map { $0.depth }.max()!
        for i in 0..<(number.count - 1) where number[i].depth == deepest && number[i + 1].depth == deepest {
            let value = 3 * number[i].value + 2 * number[i + 1].value
            number.remove(at: i + 1)
            number[i] = (value, deepest - 1)
            break
        }
    }
    return number[0].value
}

let numbers = readLines().map { parseNumber($0) }

var total = numbers[0]
for number in numbers.dropFirst() {
    total = add(total, number)
}
let part1Res = magnitude(total)

var part2Res = 0
for i in 0..<numbers.count {
    for j in 0..<numbers.count where i != j {
        part2Res = max(part2Res, magnitude(add(numbers[i], numbers[j])))
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
