import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readRaw() -> String {
    return try! String(contentsOfFile: inputPath(), encoding: .utf8)
}

func readText() -> String {
    return readRaw().trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

var dist: [[Int]] = []
var useful: [Int] = []  // the valves with flow
var flows: [Int] = []

// Tries every order of opening valves, keeping the best pressure for each set of opened valves
func search(_ valve: Int, _ timeLeft: Int, _ opened: Int, _ pressure: Int, _ best: inout [Int: Int]) {
    best[opened] = max(best[opened] ?? 0, pressure)
    for (i, target) in useful.enumerated() {
        if opened & (1 << i) != 0 { continue }
        let remaining = timeLeft - dist[valve][target] - 1
        if remaining <= 0 { continue }
        search(target, remaining, opened | (1 << i), pressure + remaining * flows[target], &best)
    }
}

let fileContent = readLines()

var index: [String: Int] = [:]
var tunnels: [[String]] = []
for line in fileContent {
    // "Valve AA has flow rate=0; tunnels lead to valves DD, II, BB"
    let parts = words(line.replacingOccurrences(of: ",", with: ""))
    index[parts[1]] = flows.count
    flows.append(Int(parts[4].replacingOccurrences(of: "rate=", with: "").replacingOccurrences(of: ";", with: ""))!)
    tunnels.append(Array(parts[9...]))
}

// Floyd-Warshall: time from every valve to every other one
let n = flows.count
dist = [[Int]](repeating: [Int](repeating: 1000000, count: n), count: n)
for i in 0..<n {
    dist[i][i] = 0
    for name in tunnels[i] { dist[i][index[name]!] = 1 }
}
for k in 0..<n {
    for i in 0..<n {
        for j in 0..<n {
            dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
        }
    }
}

useful = (0..<n).filter { flows[$0] > 0 }

var bestAlone: [Int: Int] = [:]
search(index["AA"]!, 30, 0, 0, &bestAlone)
let part1Res = bestAlone.values.max()!

// Part 2: you and the elephant open different valves, so look for two sets with nothing in common
var bestPair: [Int: Int] = [:]
search(index["AA"]!, 26, 0, 0, &bestPair)
let options = Array(bestPair)
var part2Res = 0
for i in 0..<options.count {
    for j in i..<options.count where options[i].key & options[j].key == 0 {
        part2Res = max(part2Res, options[i].value + options[j].value)
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
