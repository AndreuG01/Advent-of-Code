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

let players = readText().components(separatedBy: "\n\n").map { words($0, "\n").dropFirst().map { Int($0)! } }

func score(_ deck: [Int]) -> Int {
    return deck.enumerated().reduce(0) { $0 + (deck.count - $1.offset) * $1.element }
}

// Returns the winner and their deck
func recursiveCombat(_ start1: [Int], _ start2: [Int]) -> (Int, [Int]) {
    var deck1 = start1
    var deck2 = start2
    var seen = Set<[Int]>()
    while !deck1.isEmpty && !deck2.isEmpty {
        // A 0 separates the decks, because no card has that value
        if !seen.insert(deck1 + [0] + deck2).inserted {
            return (1, deck1)
        }

        let card1 = deck1.removeFirst()
        let card2 = deck2.removeFirst()

        var winner = card1 > card2 ? 1 : 2
        if deck1.count >= card1 && deck2.count >= card2 {
            winner = recursiveCombat(Array(deck1[..<card1]), Array(deck2[..<card2])).0
        }

        if winner == 1 {
            deck1 += [card1, card2]
        } else {
            deck2 += [card2, card1]
        }
    }
    return deck1.isEmpty ? (2, deck2) : (1, deck1)
}

var deck1 = players[0]
var deck2 = players[1]
while !deck1.isEmpty && !deck2.isEmpty {
    let card1 = deck1.removeFirst()
    let card2 = deck2.removeFirst()
    if card1 > card2 {
        deck1 += [card1, card2]
    } else {
        deck2 += [card2, card1]
    }
}
let part1Res = score(deck1.isEmpty ? deck2 : deck1)
let part2Res = score(recursiveCombat(players[0], players[1]).1)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
