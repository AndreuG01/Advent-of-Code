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

func knotRound(_ marks: inout [Int], _ lengths: [Int], _ position: inout Int, _ skip: inout Int) {
    let size = marks.count
    for length in lengths {
        for i in 0..<(length / 2) {
            marks.swapAt((position + i) % size, (position + length - 1 - i) % size)
        }
        position = (position + length + skip) % size
        skip += 1
    }
}

func knotHash(_ text: String) -> String {
    let lengths = text.utf8.map { Int($0) } + [17, 31, 73, 47, 23]
    var marks = Array(0..<256)
    var position = 0
    var skip = 0
    for _ in 0..<64 {
        knotRound(&marks, lengths, &position, &skip)
    }

    var hashText = ""
    for block in stride(from: 0, to: 256, by: 16) {
        let dense = marks[block..<(block + 16)].reduce(0, ^)
        hashText += String(format: "%02x", dense)
    }
    return hashText
}

let fileContent = readText()

// The example uses a list of 5 marks instead of 256
let size = inputPath().contains("example") ? 5 : 256

var marks = Array(0..<size)
var position = 0
var skip = 0
knotRound(&marks, words(fileContent, ",").map { Int($0)! }, &position, &skip)

let part1Res = marks[0] * marks[1]
let part2Res = knotHash(fileContent)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
