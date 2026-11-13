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

let stream = Array(readText().utf8)

var part1Res = 0
var part2Res = 0

var depth = 0
var inGarbage = false
var i = 0
while i < stream.count {
    let char = Character(UnicodeScalar(stream[i]))
    if inGarbage {
        if char == "!" {
            i += 1  // skip the canceled character
        } else if char == ">" {
            inGarbage = false
        } else {
            part2Res += 1
        }
    } else if char == "<" {
        inGarbage = true
    } else if char == "{" {
        depth += 1
        part1Res += depth
    } else if char == "}" {
        depth -= 1
    }
    i += 1
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
