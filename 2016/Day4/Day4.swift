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

func checksum(_ name: String) -> String {
    var counts: [Character: Int] = [:]
    for letter in name where letter != "-" {
        counts[letter, default: 0] += 1
    }
    // Most common letters first, ties in alphabetical order
    let letters = counts.keys.sorted { (counts[$0]!, $1) > (counts[$1]!, $0) }
    return String(letters.prefix(5))
}

func decrypt(_ name: String, _ sector: Int) -> String {
    var res = ""
    for char in name.utf8 {
        if char == UInt8(ascii: "-") {
            res += " "
        } else {
            res.append(Character(UnicodeScalar(UInt8((Int(char) - 97 + sector) % 26 + 97))))
        }
    }
    return res
}

let fileContent = readLines()

var part1Res = 0
var part2Res = 0

for line in fileContent {
    // e.g. "aaaaa-bbb-z-y-x-123[abxyz]"
    let dash = line.lastIndex(of: "-")!
    let bracket = line.firstIndex(of: "[")!
    let name = String(line[..<dash])
    let sector = Int(line[line.index(after: dash)..<bracket])!
    let expected = String(line[line.index(after: bracket)...].dropLast())

    if checksum(name) == expected {
        part1Res += sector
        if decrypt(name, sector).contains("northpole") {
            part2Res = sector
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
