import CryptoKit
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

func solve() {
    let door = Array(readText().utf8)
    let hex = Array("0123456789abcdef")

    var part1Res = ""
    var positions = [Character](repeating: " ", count: 8)  // the password of part 2 is filled in any order

    var index = 0
    while positions.contains(" ") {
        let digest = Array(Insecure.MD5.hash(data: door + Array(String(index).utf8)))
        index += 1

        // Each byte is two hex digits
        if digest[0] == 0 && digest[1] == 0 && digest[2] < 16 {
            let sixth = Int(digest[2] & 15)
            let seventh = Int(digest[3] >> 4)
            if part1Res.count < 8 {
                part1Res.append(hex[sixth])
            }
            if sixth < 8 && positions[sixth] == " " {  // only the first one counts
                positions[sixth] = hex[seventh]
            }
        }
    }

    print("Part 1 res: \(part1Res)")
    print("Part 2 res: \(String(positions))")
}

solve()
