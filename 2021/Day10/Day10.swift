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

let closingCharacters: [Character: Character] = ["[": "]", "(": ")", "<": ">", "{": "}"]
let corruptedScore: [Character: Int] = [")": 3, "]": 57, "}": 1197, ">": 25137]
let closingScore: [Character: Int] = [")": 1, "]": 2, "}": 3, ">": 4]

var part1Res = 0
var scoreList: [Int] = []

for line in readLines() {
    var stack: [Character] = []
    var corrupted = false
    for char in line {
        if closingCharacters[char] != nil {
            // If the character is not a closing character, push it to the stack
            stack.append(char)
        } else if closingCharacters[stack.removeLast()]! != char {
            // The top character does not close the chunk
            part1Res += corruptedScore[char]!
            corrupted = true
            break
        }
    }

    if !corrupted {
        scoreList.append(stack.reversed().reduce(0) { $0 * 5 + closingScore[closingCharacters[$1]!]! })
    }
}

let part2Res = scoreList.sorted()[scoreList.count / 2]

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
