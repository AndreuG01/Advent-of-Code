import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func getHash(_ input: String) -> Int {
    var res = 0
    for character in input.utf8 {
        res += Int(character)
        res *= 17
        res %= 256
    }
    return res
}

func part1(_ input: [String]) -> Int {
    return input.reduce(0) { $0 + getHash($1) }
}

func part2(_ input: [String]) -> Int {
    var boxes = [[(label: String, focalLength: Int)]](repeating: [], count: 256)

    for string in input {
        if string.contains("=") {
            let newStr = string.split(separator: "=").map(String.init)
            let boxStr = newStr[0]
            let focalLength = Int(newStr[1])!
            let box = getHash(boxStr)
            if let idx = boxes[box].firstIndex(where: { $0.label == boxStr }) {
                boxes[box][idx].focalLength = focalLength
            } else {
                boxes[box].append((boxStr, focalLength))
            }
        } else {
            let boxStr = String(string.dropLast())
            boxes[getHash(boxStr)].removeAll { $0.label == boxStr }
        }
    }

    var res = 0
    for (key, val) in boxes.enumerated() {
        for (pos, elem) in val.enumerated() {
            res += (key + 1) * (pos + 1) * elem.focalLength
        }
    }
    return res
}

let strings = readLines()[0].split(separator: ",").map(String.init)

print("Part 1 res: \(part1(strings))")
print("Part 2 res: \(part2(strings))")
