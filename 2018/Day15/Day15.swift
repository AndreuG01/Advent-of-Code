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

// Positions are (row, column), so comparing them is comparing in reading order
struct Pos: Hashable, Comparable {
    let row: Int
    let column: Int

    static func < (a: Pos, b: Pos) -> Bool {
        return (a.row, a.column) < (b.row, b.column)
    }
}

func neighbours(_ pos: Pos) -> [Pos] {
    // Also in reading order
    return [Pos(row: pos.row - 1, column: pos.column), Pos(row: pos.row, column: pos.column - 1),
            Pos(row: pos.row, column: pos.column + 1), Pos(row: pos.row + 1, column: pos.column)]
}

class Unit {
    let kind: Character
    var pos: Pos
    let attack: Int
    var hp = 200

    init(_ kind: Character, _ pos: Pos, _ attack: Int) {
        self.kind = kind
        self.pos = pos
        self.attack = attack
    }
}

func distancesFrom(_ start: Pos, _ walls: Set<Pos>, _ occupied: Set<Pos>) -> [Pos: Int] {
    var distances = [start: 0]
    var queue = [start]
    var head = 0
    while head < queue.count {
        let curr = queue[head]
        head += 1
        for pos in neighbours(curr) where !walls.contains(pos) && !occupied.contains(pos) && distances[pos] == nil {
            distances[pos] = distances[curr]! + 1
            queue.append(pos)
        }
    }
    return distances
}

func move(_ unit: Unit, _ enemies: [Unit], _ walls: Set<Pos>, _ occupied: inout Set<Pos>) {
    let around = neighbours(unit.pos)
    if enemies.contains(where: { around.contains($0.pos) }) { return }

    let distances = distancesFrom(unit.pos, walls, occupied)

    // Nearest square, the first in reading order if tied
    var chosen: Pos? = nil
    for enemy in enemies {
        for pos in neighbours(enemy.pos) where !walls.contains(pos) && !occupied.contains(pos) {
            guard let distance = distances[pos] else { continue }
            if chosen == nil || (distance, pos) < (distances[chosen!]!, chosen!) { chosen = pos }
        }
    }
    guard let goal = chosen else { return }

    // The first step in reading order among those on a shortest path
    let back = distancesFrom(goal, walls, occupied)
    var step: Pos? = nil
    for pos in around {
        guard let distance = back[pos] else { continue }
        if step == nil || (distance, pos) < (back[step!]!, step!) { step = pos }
    }

    occupied.remove(unit.pos)
    occupied.insert(step!)
    unit.pos = step!
}

let lines = readLines().map { Array($0) }

// Returns (outcome, whether any elf died)
func battle(_ elfAttack: Int) -> (Int, Bool) {
    var walls: Set<Pos> = []
    var units: [Unit] = []
    for (r, line) in lines.enumerated() {
        for (c, cell) in line.enumerated() {
            let pos = Pos(row: r, column: c)
            if cell == "#" { walls.insert(pos) }
            if cell == "E" { units.append(Unit("E", pos, elfAttack)) }
            if cell == "G" { units.append(Unit("G", pos, 3)) }
        }
    }
    let numElves = units.filter { $0.kind == "E" }.count

    var rounds = 0
    while true {
        units.sort { $0.pos < $1.pos }
        var occupied = Set(units.map { $0.pos })

        for unit in units where unit.hp > 0 {
            let enemies = units.filter { $0.kind != unit.kind && $0.hp > 0 }
            if enemies.isEmpty {
                let alive = units.filter { $0.hp > 0 }
                let elfDied = alive.filter { $0.kind == "E" }.count < numElves
                return (rounds * alive.map { $0.hp }.reduce(0, +), elfDied)
            }

            move(unit, enemies, walls, &occupied)

            let around = neighbours(unit.pos)
            let targets = enemies.filter { around.contains($0.pos) }
            if let target = targets.min(by: { ($0.hp, $0.pos) < ($1.hp, $1.pos) }) {
                target.hp -= unit.attack
                if target.hp <= 0 { occupied.remove(target.pos) }
            }
        }

        units = units.filter { $0.hp > 0 }
        rounds += 1
    }
}

let (part1Res, _) = battle(3)

// The lowest attack power that lets the elves win without losses
var part2Res = 0
var elfAttack = 4
while true {
    let (outcome, elfDied) = battle(elfAttack)
    if !elfDied {
        part2Res = outcome
        break
    }
    elfAttack += 1
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
