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

func rotateLeft(_ chars: [Character], _ steps: Int) -> [Character] {
    let size = chars.count
    let shift = (steps % size + size) % size
    return Array(chars[shift...] + chars[..<shift])
}

func rotateOnLetter(_ chars: [Character], _ letter: Character) -> [Character] {
    let index = chars.firstIndex(of: letter)!
    let steps = 1 + index + (index >= 4 ? 1 : 0)
    return rotateLeft(chars, -steps)
}

func apply(_ original: [Character], _ parts: [String]) -> [Character] {
    var chars = original
    if parts[0] == "swap" && parts[1] == "position" {
        chars.swapAt(Int(parts[2])!, Int(parts[5])!)
    } else if parts[0] == "swap" {
        chars.swapAt(chars.firstIndex(of: Character(parts[2]))!, chars.firstIndex(of: Character(parts[5]))!)
    } else if parts[0] == "rotate" && parts[1] == "based" {
        chars = rotateOnLetter(chars, Character(parts[6]))
    } else if parts[0] == "rotate" {
        let steps = Int(parts[2])!
        chars = rotateLeft(chars, parts[1] == "left" ? steps : -steps)
    } else if parts[0] == "reverse" {
        let x = Int(parts[2])!
        let y = Int(parts[4])!
        chars.replaceSubrange(x...y, with: chars[x...y].reversed())
    } else {  // move
        let moved = chars.remove(at: Int(parts[2])!)
        chars.insert(moved, at: Int(parts[5])!)
    }
    return chars
}

func undo(_ original: [Character], _ parts: [String]) -> [Character] {
    var chars = original
    if parts[0] == "rotate" && parts[1] == "based" {
        // No direct inverse: look for the rotation that would have given this
        for steps in 0..<chars.count {
            let candidate = rotateLeft(chars, steps)
            if rotateOnLetter(candidate, Character(parts[6])) == chars {
                return candidate
            }
        }
    } else if parts[0] == "rotate" {
        let steps = Int(parts[2])!
        return rotateLeft(chars, parts[1] == "left" ? -steps : steps)
    } else if parts[0] == "move" {
        let moved = chars.remove(at: Int(parts[5])!)
        chars.insert(moved, at: Int(parts[2])!)
        return chars
    }
    return apply(chars, parts)  // swaps and reversals undo themselves
}

let fileContent = readLines()

// The example scrambles a shorter password
let isExample = inputPath().contains("example")
let password = isExample ? "abcde" : "abcdefgh"
let scrambled = isExample ? "decab" : "fbgdceah"

let operations = fileContent.map { words($0) }

var chars = Array(password)
for parts in operations {
    chars = apply(chars, parts)
}
let part1Res = String(chars)

chars = Array(scrambled)
for parts in operations.reversed() {
    chars = undo(chars, parts)
}
let part2Res = String(chars)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
