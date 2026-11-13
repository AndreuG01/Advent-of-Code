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

func highScore(_ numPlayers: Int, _ lastMarble: Int) -> Int {
    // Swift has no deque, so the circle is a linked list kept in two arrays:
    // next[marble] and previous[marble] are the marbles at each side of it
    var next = [Int](repeating: 0, count: lastMarble + 1)
    var previous = [Int](repeating: 0, count: lastMarble + 1)
    var scores = [Int](repeating: 0, count: numPlayers)
    var current = 0
    for marble in 1...lastMarble {
        if marble % 23 == 0 {
            for _ in 0..<7 { current = previous[current] }
            scores[marble % numPlayers] += marble + current
            next[previous[current]] = next[current]
            previous[next[current]] = previous[current]
            current = next[current]
        } else {
            let left = next[current]
            let right = next[left]
            next[left] = marble
            previous[marble] = left
            next[marble] = right
            previous[right] = marble
            current = marble
        }
    }
    return scores.max()!
}

// e.g. "10 players; last marble is worth 1618 points"
let numbers = numbersIn(readText())
let (numPlayers, lastMarble) = (numbers[0], numbers[1])

print("Part 1 res: \(highScore(numPlayers, lastMarble))")
print("Part 2 res: \(highScore(numPlayers, lastMarble * 100))")
