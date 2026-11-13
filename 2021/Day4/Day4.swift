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

struct ElementBingo {
    let num: Int
    var visited = false
}

typealias Bingo = [[ElementBingo]]

func readBingos(_ fileContent: [String]) -> [Bingo] {
    let numbers = fileContent.dropFirst().flatMap { words($0) }.map { Int($0)! }
    return stride(from: 0, to: numbers.count, by: 25).map { start in
        (0..<5).map { row in (0..<5).map { ElementBingo(num: numbers[start + row * 5 + $0]) } }
    }
}

func bingoWins(_ bingo: Bingo) -> Bool {
    return (0..<5).contains { i in
        (0..<5).allSatisfy { bingo[i][$0].visited } || (0..<5).allSatisfy { bingo[$0][i].visited }
    }
}

func getWinningBingo(_ bingos: [Bingo]) -> Int? {
    return bingos.firstIndex(where: bingoWins)
}

func markNumberVisited(_ bingos: inout [Bingo], _ number: Int) {
    for b in 0..<bingos.count {
        for i in 0..<5 {
            for j in 0..<5 where bingos[b][i][j].num == number {
                bingos[b][i][j].visited = true
            }
        }
    }
}

func getScoreBingo(_ bingo: Bingo, _ lastNumCalled: Int) -> Int {
    return bingo.joined().filter { !$0.visited }.reduce(0) { $0 + $1.num } * lastNumCalled
}

let fileContent = readLines()

let intNumbers = words(fileContent[0], ",").map { Int($0)! }

var part1Res = 0
var part2Res = 0

// Part 1: the first bingo to win
var allBingos = readBingos(fileContent)
for number in intNumbers {
    markNumberVisited(&allBingos, number)
    if let winningBingo = getWinningBingo(allBingos) {
        part1Res = getScoreBingo(allBingos[winningBingo], number)
        break
    }
}

// Part 2: the last bingo to win
allBingos = readBingos(fileContent)
for number in intNumbers {
    markNumberVisited(&allBingos, number)
    var winningBingo = getWinningBingo(allBingos)
    // More than one bingo can win at the same time, so all the winning ones have to go
    while let winner = winningBingo, allBingos.count != 1 {
        allBingos.remove(at: winner)
        winningBingo = getWinningBingo(allBingos)
    }
    if let last = winningBingo, allBingos.count == 1 {
        part2Res = getScoreBingo(allBingos[last], number)
        break
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
