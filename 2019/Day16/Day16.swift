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

func phase(_ signal: [Int]) -> [Int] {
    // The pattern of output i is blocks of i + 1 values: 0, 1, 0, -1.
    // With running sums, each block is a single subtraction
    let size = signal.count
    var sums = [Int](repeating: 0, count: size + 1)
    for i in 0..<size {
        sums[i + 1] = sums[i] + signal[i]
    }
    var result: [Int] = []
    for i in 0..<size {
        let block = i + 1
        var total = 0
        var sign = 1
        var start = i
        while start < size {
            total += sign * (sums[min(start + block, size)] - sums[start])
            sign = -sign
            start += 2 * block
        }
        result.append(abs(total) % 10)
    }
    return result
}

let fileContent = readText()
let digits = fileContent.utf8.map { Int($0) - 48 }

var signal = digits
for _ in 0..<100 {
    signal = phase(signal)
}
let part1Res = signal[..<8].map(String.init).joined()

// The message is in the second half of the signal. There the pattern is only
// zeros and then ones, so each digit is the sum of itself and all the next ones
let offset = Int(fileContent.prefix(7))!
let totalSize = digits.count * 10000
var part2Res = "0"
if totalSize / 2 <= offset && offset < totalSize {
    var tail = (offset..<totalSize).reversed().map { digits[$0 % digits.count] }
    for _ in 0..<100 {
        var sum = 0
        for i in 0..<tail.count {
            sum = (sum + tail[i]) % 10
            tail[i] = sum
        }
    }
    part2Res = tail.reversed().prefix(8).map(String.init).joined()
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
