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

func groupSizes(_ password: [UInt8]) -> [Int] {
    // The digits never decrease, so equal digits are always next to each other
    var sizes = [1]
    for i in 1..<password.count {
        if password[i] == password[i - 1] {
            sizes[sizes.count - 1] += 1
        } else {
            sizes.append(1)
        }
    }
    return sizes
}

func neverDecreases(_ password: [UInt8]) -> Bool {
    for i in 1..<password.count where password[i] < password[i - 1] {
        return false
    }
    return true
}

let range = readText().split(separator: "-").map { Int($0)! }

var part1Res = 0
var part2Res = 0
for number in range[0]...range[1] {
    let password = Array(String(number).utf8)
    if !neverDecreases(password) { continue }
    let sizes = groupSizes(password)
    if sizes.max()! >= 2 { part1Res += 1 }
    if sizes.contains(2) { part2Res += 1 }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
