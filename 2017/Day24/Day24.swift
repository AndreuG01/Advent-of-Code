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

let components = readLines().map { line -> (Int, Int) in
    let ports = words(line, "/")
    return (Int(ports[0])!, Int(ports[1])!)
}
var used = [Bool](repeating: false, count: components.count)

var part1Res = 0
var longest = 0
var part2Res = 0

func build(_ port: Int, _ length: Int, _ strength: Int) {
    part1Res = max(part1Res, strength)
    if (length, strength) > (longest, part2Res) {
        longest = length
        part2Res = strength
    }

    for (i, (a, b)) in components.enumerated() {
        if used[i] || (port != a && port != b) { continue }
        used[i] = true
        build(port == a ? b : a, length + 1, strength + a + b)
        used[i] = false
    }
}

build(0, 0, 0)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
