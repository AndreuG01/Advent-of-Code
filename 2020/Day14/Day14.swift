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

func maskValue(_ mask: String, _ xBecomes: String) -> Int {
    return Int(mask.replacingOccurrences(of: "X", with: xBecomes), radix: 2)!
}

func floatingAddresses(_ address: Int, _ mask: String) -> [Int] {
    // The 1s of the mask set bits and each X doubles the addresses
    var addresses = [address | maskValue(mask, "0")]
    for (i, char) in mask.enumerated() where char == "X" {
        let bit = 1 << (mask.count - 1 - i)
        addresses = addresses.map { $0 & ~bit } + addresses.map { $0 | bit }
    }
    return addresses
}

var memory: [Int: Int] = [:]
var memory2: [Int: Int] = [:]
var mask = ""

for line in readLines() {
    let parts = line.components(separatedBy: " = ")
    if parts[0] == "mask" {
        mask = parts[1]
    } else {
        let address = Int(parts[0].dropFirst(4).dropLast())!
        let value = Int(parts[1])!
        // The 1s of the mask set bits, the 0s clear them
        memory[address] = (value | maskValue(mask, "0")) & maskValue(mask, "1")
        // Part 2: the mask now changes where the values go
        for floating in floatingAddresses(address, mask) {
            memory2[floating] = value
        }
    }
}

print("Part 1 res: \(memory.values.reduce(0, +))")
print("Part 2 res: \(memory2.values.reduce(0, +))")
