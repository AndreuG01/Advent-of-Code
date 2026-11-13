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

let numbers = numbersIn(readText())

// Returns (position after the node, sum of its metadata, value of the node)
func readNode(_ start: Int) -> (Int, Int, Int) {
    var pos = start
    let (numChildren, numMetadata) = (numbers[pos], numbers[pos + 1])
    pos += 2

    var metadataSum = 0
    var childValues: [Int] = []
    for _ in 0..<numChildren {
        let (next, childSum, childValue) = readNode(pos)
        pos = next
        metadataSum += childSum
        childValues.append(childValue)
    }

    let metadata = numbers[pos..<(pos + numMetadata)]
    metadataSum += metadata.reduce(0, +)

    var value = 0
    if numChildren == 0 {
        value = metadata.reduce(0, +)
    } else {
        // Metadata entries are 1-based indexes; the ones out of range count as 0
        for m in metadata where 1 <= m && m <= numChildren {
            value += childValues[m - 1]
        }
    }

    return (pos + numMetadata, metadataSum, value)
}

let (_, part1Res, part2Res) = readNode(0)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
