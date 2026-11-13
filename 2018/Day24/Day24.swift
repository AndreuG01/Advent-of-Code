import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readText() -> String {
    let text = try! String(contentsOfFile: inputPath(), encoding: .utf8)
    var end = text.endIndex
    while end > text.startIndex && text[text.index(before: end)].isWhitespace {
        end = text.index(before: end)
    }
    return String(text[..<end])
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

// Every integer in a line, with its sign when it has one
func numbersIn(_ line: String) -> [Int] {
    let chars = Array(line.utf8)
    var numbers: [Int] = []
    var i = 0
    func isDigit(_ c: UInt8) -> Bool { return c >= 48 && c <= 57 }
    while i < chars.count {
        let negative = chars[i] == 45 && i + 1 < chars.count && isDigit(chars[i + 1])
        if isDigit(chars[i]) || negative {
            var end = i + (negative ? 1 : 0)
            var value = 0
            while end < chars.count && isDigit(chars[end]) {
                value = value * 10 + Int(chars[end]) - 48
                end += 1
            }
            numbers.append(negative ? -value : value)
            i = end
        } else {
            i += 1
        }
    }
    return numbers
}

class Group {
    let army: String
    var units: Int
    let hp: Int
    var damage: Int
    let initiative: Int
    let damageType: String
    var weak: Set<String> = []
    var immune: Set<String> = []

    init(_ army: String, _ line: String) {
        self.army = army
        let numbers = numbersIn(line)
        units = numbers[0]
        hp = numbers[1]
        damage = numbers[2]
        initiative = numbers[3]

        let words = line.split(separator: " ").map(String.init)
        damageType = words[words.firstIndex(of: "damage")! - 1]

        if let open = line.firstIndex(of: "("), let close = line.firstIndex(of: ")") {
            let traits = String(line[line.index(after: open)..<close])
            for text in traits.components(separatedBy: "; ") {
                let parts = text.components(separatedBy: " to ")
                let types = Set(parts[1].components(separatedBy: ", "))
                if parts[0] == "weak" {
                    weak = types
                } else {
                    immune = types
                }
            }
        }
    }

    var effectivePower: Int {
        return units * damage
    }

    func damageTo(_ other: Group) -> Int {
        if other.immune.contains(damageType) { return 0 }
        if other.weak.contains(damageType) { return 2 * effectivePower }
        return effectivePower
    }
}

let fileContent = readText()

func readGroups(_ boost: Int) -> [Group] {
    var groups: [Group] = []
    for block in fileContent.components(separatedBy: "\n\n") {
        let lines = block.split(separator: "\n").map(String.init)
        let army = String(lines[0].dropLast())
        for line in lines[1...] {
            let group = Group(army, line)
            if army == "Immune System" { group.damage += boost }
            groups.append(group)
        }
    }
    return groups
}

// Returns (the winning army, nil if nobody can win, and its units left)
func fight(_ boost: Int) -> (String?, Int) {
    var groups = readGroups(boost)
    while Set(groups.map { $0.army }).count == 2 {
        // Target selection
        var targets: [ObjectIdentifier: Group] = [:]
        var chosen: Set<ObjectIdentifier> = []
        let selectionOrder = groups.sorted { (-$0.effectivePower, -$0.initiative) < (-$1.effectivePower, -$1.initiative) }
        for group in selectionOrder {
            let options = groups.filter {
                $0.army != group.army && !chosen.contains(ObjectIdentifier($0)) && group.damageTo($0) > 0
            }
            let target = options.max {
                (group.damageTo($0), $0.effectivePower, $0.initiative) < (group.damageTo($1), $1.effectivePower, $1.initiative)
            }
            if let target = target {
                targets[ObjectIdentifier(group)] = target
                chosen.insert(ObjectIdentifier(target))
            }
        }

        // Attacking
        var killed = 0
        for group in groups.sorted(by: { $0.initiative > $1.initiative }) {
            if group.units > 0, let target = targets[ObjectIdentifier(group)] {
                let losses = min(group.damageTo(target) / target.hp, target.units)
                target.units -= losses
                killed += losses
            }
        }

        // Neither side can hurt the other any more
        if killed == 0 { return (nil, 0) }
        groups = groups.filter { $0.units > 0 }
    }

    return (groups[0].army, groups.map { $0.units }.reduce(0, +))
}

let (_, part1Res) = fight(0)

var part2Res = 0
var boost = 1
while true {
    let (winner, units) = fight(boost)
    if winner == "Immune System" {
        part2Res = units
        break
    }
    boost += 1
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
