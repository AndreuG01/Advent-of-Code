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

let hexDigits = Array("0123456789abcdef".utf8)

func hexMd5(_ message: [UInt8]) -> [UInt8] {
    var res = [UInt8](repeating: 0, count: 32)
    var i = 0
    for byte in Insecure.MD5.hash(data: message) {
        res[i] = hexDigits[Int(byte >> 4)]
        res[i + 1] = hexDigits[Int(byte & 15)]
        i += 2
    }
    return res
}

func hasFive(_ hash: [UInt8], _ letter: UInt8) -> Bool {
    var run = 0
    for char in hash {
        run = char == letter ? run + 1 : 0
        if run == 5 { return true }
    }
    return false
}

func find64thKey(_ salt: String, _ stretch: Int) -> Int {
    var hashes: [[UInt8]] = []  // each hash is needed by the next 1000 indices, so keep them

    func fillUntil(_ index: Int) {
        while hashes.count <= index {
            var digest = hexMd5(Array("\(salt)\(hashes.count)".utf8))
            for _ in 0..<stretch {
                digest = hexMd5(digest)
            }
            hashes.append(digest)
        }
    }

    var keys = 0
    var index = 0
    while true {
        fillUntil(index + 1000)
        let current = hashes[index]
        for i in 0..<(current.count - 2) where current[i] == current[i + 1] && current[i] == current[i + 2] {
            if hashes[(index + 1)...(index + 1000)].contains(where: { hasFive($0, current[i]) }) {
                keys += 1
                if keys == 64 {
                    return index
                }
            }
            break  // only the first triplet counts
        }
        index += 1
    }
}

let fileContent = readText()

print("Part 1 res: \(find64thKey(fileContent, 0))")
print("Part 2 res: \(find64thKey(fileContent, 2016))")
