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

let required = ["byr", "iyr", "eyr", "hgt", "hcl", "ecl", "pid"]

func isDigits(_ value: String) -> Bool {
    return !value.isEmpty && value.allSatisfy { "0123456789".contains($0) }
}

func validYear(_ value: String, _ low: Int, _ high: Int) -> Bool {
    if value.count != 4 || !isDigits(value) { return false }
    return low <= Int(value)! && Int(value)! <= high
}

func validHeight(_ value: String) -> Bool {
    let number = String(value.dropLast(2))
    let unit = String(value.suffix(2))
    if !isDigits(number) { return false }
    if unit == "cm" { return 150 <= Int(number)! && Int(number)! <= 193 }
    if unit == "in" { return 59 <= Int(number)! && Int(number)! <= 76 }
    return false
}

func validValues(_ passport: [String: String]) -> Bool {
    let hair = passport["hcl"]!
    return validYear(passport["byr"]!, 1920, 2002)
        && validYear(passport["iyr"]!, 2010, 2020)
        && validYear(passport["eyr"]!, 2020, 2030)
        && validHeight(passport["hgt"]!)
        && hair.count == 7 && hair.first! == "#" && hair.dropFirst().allSatisfy { "0123456789abcdef".contains($0) }
        && ["amb", "blu", "brn", "gry", "grn", "hzl", "oth"].contains(passport["ecl"]!)
        && passport["pid"]!.count == 9 && isDigits(passport["pid"]!)
}

var part1Res = 0
var part2Res = 0

for block in readText().components(separatedBy: "\n\n") {
    var passport: [String: String] = [:]
    for field in block.split(whereSeparator: { $0 == " " || $0 == "\n" }) {
        let parts = words(String(field), ":")
        passport[parts[0]] = parts[1]
    }
    if required.allSatisfy({ passport[$0] != nil }) {
        part1Res += 1
        if validValues(passport) {
            part2Res += 1
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
