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

func groveCoordinates(_ numbers: [Int], _ key: Int, _ rounds: Int) -> Int {
    let n = numbers.count
    // Numbers repeat, so what moves around are their original positions
    var order = Array(0..<n)

    for _ in 0..<rounds {
        for i in 0..<n {
            let position = order.firstIndex(of: i)!
            order.remove(at: position)
            var target = (position + numbers[i] * key) % (n - 1)
            if target < 0 { target += n - 1 }
            order.insert(i, at: target)
        }
    }

    let zeroPosition = order.firstIndex(of: numbers.firstIndex(of: 0)!)!
    return [1000, 2000, 3000].reduce(0) { $0 + numbers[order[(zeroPosition + $1) % n]] * key }
}

let numbers = readLines().map { Int($0)! }

let part1Res = groveCoordinates(numbers, 1, 1)
let part2Res = groveCoordinates(numbers, 811589153, 10)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
