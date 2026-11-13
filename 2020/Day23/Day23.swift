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

let labels = readText().map { $0.wholeNumberValue! }

func play(_ cups: [Int], _ moves: Int) -> [Int] {
    // nextCup[c] = the cup clockwise of c, so moving cups is only changing three links
    let total = cups.count
    var nextCup = [Int](repeating: 0, count: total + 1)
    for i in 0..<total {
        nextCup[cups[i]] = cups[(i + 1) % total]
    }

    var current = cups[0]
    for _ in 0..<moves {
        let first = nextCup[current]
        let second = nextCup[first]
        let third = nextCup[second]

        var destination = current > 1 ? current - 1 : total
        while destination == first || destination == second || destination == third {
            destination = destination > 1 ? destination - 1 : total
        }

        nextCup[current] = nextCup[third]
        nextCup[third] = nextCup[destination]
        nextCup[destination] = first
        current = nextCup[current]
    }
    return nextCup
}

var nextCup = play(labels, 100)
var part1Res = ""
var cup = nextCup[1]
while cup != 1 {
    part1Res += String(cup)
    cup = nextCup[cup]
}

// Part 2: the same game with many more cups
let cups = labels + Array((labels.max()! + 1)...1000000)
nextCup = play(cups, 10000000)
let part2Res = nextCup[1] * nextCup[nextCup[1]]

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
