import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

let strengthPart1 = Array("23456789TJQKA")
let strengthPart2 = Array("J23456789TQKA")

typealias HandMap = [(letter: Character, amount: Int)]
typealias Hand = (cards: [Character], score: Int)

func occurencesHand(_ handStr: String) -> HandMap {
    var handMap: HandMap = []
    for letter in handStr {
        if let idx = handMap.firstIndex(where: { $0.letter == letter }) {
            handMap[idx].amount += 1
        } else {
            handMap.append((letter, 1))
        }
    }

    // Sort letters based on their occurrences, keeping the order of equal ones
    let order = handMap.enumerated().sorted {
        $0.element.amount != $1.element.amount ? $0.element.amount > $1.element.amount : $0.offset < $1.offset
    }
    return order.map { $0.element }
}

func assignJ(_ original: HandMap) -> HandMap {
    var handMap = original
    var numJ = 0
    for i in 0..<handMap.count where handMap[i].letter == "J" {
        numJ = handMap[i].amount
        handMap[i].amount -= numJ
    }

    if handMap[0].letter == "J" && handMap.count > 1 {
        handMap[1].amount += numJ
    } else {
        handMap[0].amount += numJ
    }
    return handMap
}

func countWith(_ handMap: HandMap, _ amount: Int) -> Int {
    return handMap.filter { $0.amount == amount }.count
}

func assignScore(_ handMap: HandMap) -> Int {
    if countWith(handMap, 5) > 0 { return 6 }  // Five of a kind
    if countWith(handMap, 4) > 0 { return 5 }  // Four of a kind
    if countWith(handMap, 3) > 0 && countWith(handMap, 2) > 0 { return 4 }  // Full house
    if countWith(handMap, 3) > 0 { return 3 }  // Three of a kind
    if countWith(handMap, 2) == 2 { return 2 }  // Two pair
    if countWith(handMap, 2) > 0 { return 1 }  // One pair
    return 0  // High card
}

// True if hand1 is stronger than hand2
func stronger(_ hand1: Hand, _ hand2: Hand, _ strength: [Character]) -> Bool {
    if hand1.score != hand2.score { return hand1.score > hand2.score }
    for i in 0..<hand1.cards.count where hand1.cards[i] != hand2.cards[i] {
        return strength.firstIndex(of: hand1.cards[i])! > strength.firstIndex(of: hand2.cards[i])!
    }
    return false
}

var handScoresPart1: [Hand] = []
var handScoresPart2: [Hand] = []
var bids: [String: Int] = [:]

for line in readLines() {
    let parts = line.split(separator: " ").map(String.init)
    let hand = parts[0]
    bids[hand] = Int(parts[1])!
    handScoresPart1.append((Array(hand), assignScore(occurencesHand(hand))))
    handScoresPart2.append((Array(hand), assignScore(assignJ(occurencesHand(hand)))))
}

handScoresPart1.sort { stronger($0, $1, strengthPart1) }
handScoresPart2.sort { stronger($0, $1, strengthPart2) }

let totalCards = handScoresPart1.count
var part1Res = 0
var part2Res = 0
for i in 0..<totalCards {
    part1Res += bids[String(handScoresPart1[i].cards)]! * (totalCards - i)
    part2Res += bids[String(handScoresPart2[i].cards)]! * (totalCards - i)
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
