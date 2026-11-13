import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

let digits = ["one", "two", "three", "four", "five", "six", "seven", "eight", "nine"]

var part1Res = 0
var part2Res = 0

for line in readLines() {
    let chars = Array(line.utf8)
    var nums1: [Int] = []
    var nums2: [Int] = []
    for pos in 0..<chars.count {
        if chars[pos] >= 48 && chars[pos] <= 57 {
            nums1.append(Int(chars[pos]) - 48)
            nums2.append(Int(chars[pos]) - 48)
        }
        for (digit, val) in digits.enumerated() {
            if chars[pos...].starts(with: Array(val.utf8)) {
                nums2.append(digit + 1)
            }
        }
    }
    if let first = nums1.first, let last = nums1.last { part1Res += first * 10 + last }
    if let first = nums2.first, let last = nums2.last { part2Res += first * 10 + last }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
