import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

typealias Pattern = [[Character]]

struct Reflection: Equatable {
    var vert: Int? = nil
    var hor: Int? = nil
}

func transpose(_ pattern: Pattern) -> Pattern {
    return (0..<pattern[0].count).map { j in pattern.map { $0[j] } }
}

func verticalReflection(_ pattern: Pattern, _ col: Int) -> Bool {
    let numCols = pattern[0].count
    for row in pattern {
        for j in 0..<numCols {
            let symCol = col * 2 + 1 - j
            if 0 <= symCol && symCol < numCols && row[j] != row[symCol] { return false }
        }
    }
    return true
}

func processPattern(_ pattern: Pattern, avoid: Reflection = Reflection()) -> Reflection {
    var res = Reflection()
    for col in 0..<(pattern[0].count - 1) where col != avoid.vert && verticalReflection(pattern, col) {
        res.vert = col
        break
    }

    let transposedPattern = transpose(pattern)
    for row in 0..<(pattern.count - 1) where row != avoid.hor && verticalReflection(transposedPattern, row) {
        res.hor = row
        break
    }
    return res
}

func computeScore(_ pat: Reflection) -> Int {
    if let vert = pat.vert { return vert + 1 }
    return (pat.hor! + 1) * 100
}

func processPattern2(_ pattern: Pattern) -> Int {
    let pat = processPattern(pattern)

    for i in 0..<pattern.count {
        for j in 0..<pattern[0].count {
            var copyPat = pattern
            copyPat[i][j] = pattern[i][j] == "." ? "#" : "."

            let pat2 = processPattern(copyPat, avoid: pat)
            if pat2 != Reflection() { return computeScore(pat2) }
        }
    }
    return 0
}

var part1Res = 0
var part2Res = 0
var pattern: Pattern = []

for line in readLines() + [""] {
    if line.isEmpty {
        part1Res += computeScore(processPattern(pattern))
        part2Res += processPattern2(pattern)
        pattern = []
    } else {
        pattern.append(Array(line))
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
