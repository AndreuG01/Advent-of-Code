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

// Free cells are -1, the rest hold the id of their file
func checksum(_ disk: [Int]) -> Int {
    var res = 0
    for (i, id) in disk.enumerated() where id != -1 {
        res += i * id
    }
    return res
}

func part1(_ original: [Int]) -> Int {
    var disk = original
    var left = 0
    var right = disk.count - 1
    while true {
        while left < disk.count && disk[left] != -1 { left += 1 }
        while right > 0 && disk[right] == -1 { right -= 1 }
        if left >= right { break }
        disk.swapAt(left, right)
    }
    return checksum(disk)
}

func part2(_ original: [Int], _ slots: [(Int, Int)], _ numsAvailable: [(Int, Int)]) -> Int {
    var disk = original
    var slotsAvailable = slots
    for currNum in numsAvailable.reversed() {
        var j = 0
        while j < slotsAvailable.count {
            let currSlot = slotsAvailable[j]
            if currSlot == (0, 0) {
                j += 1
                continue
            }
            if currNum.0 <= currSlot.0 { break }
            if currNum.1 <= currSlot.1 {
                let addNum = disk[currNum.0]
                for tmp in 0..<currNum.1 {
                    disk[currSlot.0 + tmp] = addNum
                    disk[currNum.0 + tmp] = -1
                }
                if currNum.1 == currSlot.1 {
                    slotsAvailable[j] = (0, 0)
                } else {
                    slotsAvailable[j].0 += currNum.1
                    slotsAvailable[j].1 -= currNum.1
                    slotsAvailable.append(currNum)
                }
                break
            }
            j += 1
        }
    }
    return checksum(disk)
}

let fileContent = Array(readText().utf8)

var disk: [Int] = []
var slotsAvailable: [(Int, Int)] = []  // (start, length)
var numsAvailable: [(Int, Int)] = []
for (i, char) in fileContent.enumerated() {
    let length = Int(char) - 48
    if length == 0 { continue }
    if i % 2 == 0 {
        numsAvailable.append((disk.count, length))
    } else {
        slotsAvailable.append((disk.count, length))
    }
    disk += Array(repeating: i % 2 == 0 ? i / 2 : -1, count: length)
}

print("Part 1 res: \(part1(disk))")
print("Part 2 res: \(part2(disk, slotsAvailable, numsAvailable))")
