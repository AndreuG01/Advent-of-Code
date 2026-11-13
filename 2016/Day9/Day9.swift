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

func decompressedLength(_ text: ArraySlice<UInt8>, _ recursive: Bool) -> Int {
    // Only the length is needed: the decompressed text itself would be too big
    var length = 0
    var i = text.startIndex
    while i < text.endIndex {
        if text[i] == UInt8(ascii: "(") {
            let end = text[i...].firstIndex(of: UInt8(ascii: ")"))!
            let marker = words(String(decoding: text[(i + 1)..<end], as: UTF8.self), "x")
            let count = Int(marker[0])!
            let times = Int(marker[1])!
            let data = text[(end + 1)..<(end + 1 + count)]
            length += times * (recursive ? decompressedLength(data, true) : count)
            i = end + 1 + count
        } else {
            length += 1
            i += 1
        }
    }
    return length
}

// Whitespace is ignored
let text = Array(readText().utf8.filter { $0 != 32 && $0 != 10 && $0 != 13 && $0 != 9 })

print("Part 1 res: \(decompressedLength(text[...], false))")
print("Part 2 res: \(decompressedLength(text[...], true))")
