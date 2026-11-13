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

var foods: [[String]] = []
// An allergen can only be in the ingredients that all its foods share
var candidates: [String: Set<String>] = [:]

for line in readLines() {
    // e.g. "mxmxvkd kfcds sqjhc nhms (contains dairy, fish)"
    let parts = line.dropLast().components(separatedBy: " (contains ")
    let ingredients = words(parts[0])
    foods.append(ingredients)
    for allergen in parts[1].components(separatedBy: ", ") {
        if let options = candidates[allergen] {
            candidates[allergen] = options.intersection(ingredients)
        } else {
            candidates[allergen] = Set(ingredients)
        }
    }
}

let dangerous = candidates.values.reduce(Set<String>()) { $0.union($1) }
var part1Res = 0
for ingredients in foods {
    part1Res += ingredients.filter { !dangerous.contains($0) }.count
}

// Part 2: an allergen with only one ingredient left takes it from the others
var found: [String: String] = [:]
while found.count < candidates.count {
    for allergen in candidates.keys where candidates[allergen]!.count == 1 {
        let ingredient = candidates[allergen]!.first!
        found[allergen] = ingredient
        for other in candidates.keys {
            candidates[other]!.remove(ingredient)
        }
    }
}

let part2Res = found.keys.sorted().map { found[$0]! }.joined(separator: ",")

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
