import Foundation

func readText() -> String {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

let numbers = words(readText(), ",").map { Int($0)! }

func numberSpoken(_ turns: Int) -> Int {
    // lastTurn[n] = the last turn n was spoken, without the most recent number.
    // A number can't be higher than the turns, so an array is faster than a dictionary
    var lastTurn = [Int32](repeating: 0, count: max(turns, numbers.max()! + 1))
    for (i, val) in numbers.dropLast().enumerated() {
        lastTurn[val] = Int32(i + 1)
    }
    var last = numbers.last!
    for turn in numbers.count..<turns {
        let spoken = lastTurn[last] != 0 ? turn - Int(lastTurn[last]) : 0
        lastTurn[last] = Int32(turn)
        last = spoken
    }
    return last
}

print("Part 1 res: \(numberSpoken(2020))")
print("Part 2 res: \(numberSpoken(30000000))")
