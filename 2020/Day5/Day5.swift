import Foundation

func readText() -> String {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

func seatId(_ boardingPass: String) -> Int {
    // Each letter halves the range, so the pass is just a binary number
    // and row * 8 + column is that same number
    var res = 0
    for char in boardingPass {
        res = res * 2 + (char == "B" || char == "R" ? 1 : 0)
    }
    return res
}

let seats = Set(readLines().map { seatId($0) })

let part1Res = seats.max()!
var part2Res = 0

for seat in seats.min()!..<part1Res {
    if !seats.contains(seat) && seats.contains(seat - 1) && seats.contains(seat + 1) {
        part2Res = seat
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
