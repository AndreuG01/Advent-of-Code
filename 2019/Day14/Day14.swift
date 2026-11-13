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

// reactions[chemical] = (quantity made, [(quantity needed, ingredient), ...])
var reactions: [String: (quantity: Int, needed: [(amount: Int, name: String)])] = [:]

func parseAmount(_ text: String) -> (amount: Int, name: String) {
    let parts = text.split(separator: " ").map(String.init)
    return (Int(parts[0])!, parts[1])
}

for line in readLines() {
    let sides = line.components(separatedBy: " => ")
    let result = parseAmount(sides[1])
    reactions[result.name] = (result.amount, sides[0].components(separatedBy: ", ").map(parseAmount))
}

func oreFor(_ fuel: Int) -> Int {
    var ore = 0
    var leftovers: [String: Int] = [:]
    var pending: [(amount: Int, chemical: String)] = [(fuel, "FUEL")]
    while let next = pending.popLast() {
        var amount = next.amount
        let chemical = next.chemical
        if chemical == "ORE" {
            ore += amount
            continue
        }
        let used = min(amount, leftovers[chemical] ?? 0)
        leftovers[chemical, default: 0] -= used
        amount -= used
        if amount == 0 { continue }
        let reaction = reactions[chemical]!
        let times = (amount + reaction.quantity - 1) / reaction.quantity
        leftovers[chemical, default: 0] += times * reaction.quantity - amount
        for ingredient in reaction.needed {
            pending.append((ingredient.amount * times, ingredient.name))
        }
    }
    return ore
}

let part1Res = oreFor(1)

// The ore grows with the fuel, so binary search the most fuel we can pay for
let available = 1000000000000
var low = 1
var high = available
while low < high {
    let middle = (low + high + 1) / 2
    if oreFor(middle) <= available {
        low = middle
    } else {
        high = middle - 1
    }
}
let part2Res = low

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
