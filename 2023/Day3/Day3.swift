import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

let dot = UInt8(ascii: "."), star = UInt8(ascii: "*")

func isDigit(_ char: UInt8) -> Bool {
    return char >= 48 && char <= 57
}

func isPart(_ char: UInt8) -> Bool {
    return char != dot && !isDigit(char)
}

let fileContent = readLines().map { Array($0.utf8) }
let numRows = fileContent.count
let numCols = fileContent[0].count

var part1Res = 0
var part2Res = 0
var gearInfo: [Int: [Int]] = [:]

for i in 0..<numRows {
    var j = 0
    while j < numCols {
        if !isDigit(fileContent[i][j]) {
            j += 1
            continue
        }
        let start = j
        var num = 0
        while j < numCols && isDigit(fileContent[i][j]) {
            num = num * 10 + Int(fileContent[i][j]) - 48
            j += 1
        }
        let end = j - 1

        // Look at every cell around the number
        var isPartNumber = false
        for row in (i - 1)...(i + 1) {
            for col in (start - 1)...(end + 1) {
                if row < 0 || row >= numRows || col < 0 || col >= numCols { continue }
                if row == i && col >= start && col <= end { continue }
                let sym = fileContent[row][col]
                isPartNumber = isPartNumber || isPart(sym)
                if sym == star { gearInfo[row * numCols + col, default: []].append(num) }
            }
        }
        if isPartNumber { part1Res += num }
    }
}

for val in gearInfo.values where val.count == 2 {
    part2Res += val[0] * val[1]
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
