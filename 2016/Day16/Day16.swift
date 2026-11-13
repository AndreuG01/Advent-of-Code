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

func dragon(_ start: String, _ length: Int) -> [UInt8] {
    // 0 and 1 as numbers: flipping is 1 - bit
    var data = start.utf8.map { $0 - 48 }
    data.reserveCapacity(length * 2)
    while data.count < length {
        let size = data.count
        data.append(0)
        for i in stride(from: size - 1, through: 0, by: -1) {
            data.append(1 - data[i])
        }
    }
    return Array(data[..<length])
}

func checksum(_ data: [UInt8]) -> String {
    // Each round halves the length until it's odd, so a checksum character comes
    // from a chunk of size 2^rounds: it's 1 when the chunk has an even number of 1s
    var chunk = 1
    while (data.count / chunk) % 2 == 0 {
        chunk *= 2
    }

    var res = ""
    for start in stride(from: 0, to: data.count, by: chunk) {
        var ones = 0
        for i in start..<(start + chunk) {
            ones += Int(data[i])
        }
        res += ones % 2 == 0 ? "1" : "0"
    }
    return res
}

let fileContent = readText()

// The example fills a smaller disk
let disk = inputPath().contains("example") ? 20 : 272

print("Part 1 res: \(checksum(dragon(fileContent, disk)))")
print("Part 2 res: \(checksum(dragon(fileContent, 35651584)))")
