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

// Every number in the text, with its sign
func numbers(_ text: String) -> [Int] {
    var nums: [Int] = []
    var current = ""
    for char in text + " " {
        if char.isNumber || (char == "-" && current.isEmpty) {
            current.append(char)
        } else {
            if let num = Int(current) { nums.append(num) }
            current = ""
        }
    }
    return nums
}

struct Monkey {
    var items: [Int]
    let operation: [String]
    let divisibleTest: Int
    let trueDest: Int
    let falseDest: Int
    var inspectItems = 0

    func computeLevel(_ worryLevel: Int) -> Int {
        let one = operation[0] == "old" ? worryLevel : Int(operation[0])!
        let two = operation[2] == "old" ? worryLevel : Int(operation[2])!
        return operation[1] == "+" ? one + two : one * two
    }
}

func computeMonkeys(_ original: [Monkey], partA: Bool) -> Int {
    var monkeys = original
    let mod = monkeys.reduce(1) { $0 * $1.divisibleTest }

    for _ in 0..<(partA ? 20 : 10000) {
        for i in 0..<monkeys.count {
            let items = monkeys[i].items
            monkeys[i].items = []
            for item in items {
                var worryLevel = monkeys[i].computeLevel(item)
                if partA { worryLevel /= 3 } else { worryLevel %= mod }

                let dest = worryLevel % monkeys[i].divisibleTest == 0 ? monkeys[i].trueDest : monkeys[i].falseDest
                monkeys[dest].items.append(worryLevel)
                monkeys[i].inspectItems += 1
            }
        }
    }

    let inspected = monkeys.map { $0.inspectItems }.sorted()
    return inspected[inspected.count - 1] * inspected[inspected.count - 2]
}

let fileContent = readText()

var monkeys: [Monkey] = []
for text in fileContent.components(separatedBy: "\n\n") {
    let lines = words(text, "\n")
    monkeys.append(Monkey(
        items: numbers(lines[1]),
        operation: words(lines[2].components(separatedBy: "= ")[1]),
        divisibleTest: numbers(lines[3])[0],
        trueDest: numbers(lines[4])[0],
        falseDest: numbers(lines[5])[0]
    ))
}

let part1Res = computeMonkeys(monkeys, partA: true)
let part2Res = computeMonkeys(monkeys, partA: false)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
