import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func gcd(_ a: Int, _ b: Int) -> Int {
    return b == 0 ? a : gcd(b, a % b)
}

var types: [String: Character] = [:]  // name -> "%", "&" or "b"
var destinations: [String: [String]] = [:]
for line in readLines() {
    let parts = line.components(separatedBy: " -> ")
    var name = parts[0]
    if name == "broadcaster" {
        types[name] = "b"
    } else {
        types[String(name.dropFirst())] = name.first!
        name = String(name.dropFirst())
    }
    destinations[name] = parts[1].components(separatedBy: ", ")
}

var flipFlops: [String: Bool] = [:]
var memory: [String: [String: Bool]] = [:]
for (name, type) in types {
    if type == "%" { flipFlops[name] = false }
    if type == "&" { memory[name] = [:] }
}

// rx is fed by a single conjunction: it gets a low pulse when all the inputs of that
// conjunction send a high pulse at once. Each input does so with its own period
var feeder: String? = nil
var firstHigh: [String: Int] = [:]  // input of the feeder -> first button press in which it sends a high pulse
for (name, targets) in destinations {
    for target in targets {
        if memory[target] != nil { memory[target]![name] = false }
        if target == "rx" { feeder = name }
    }
}

// Returns the number of low and high pulses sent
func pushButton(_ press: Int) -> (Int, Int) {
    var low = 0, high = 0
    var queue: [(source: String, name: String, pulse: Bool)] = [("button", "broadcaster", false)]
    var head = 0
    while head < queue.count {
        let (source, name, pulse) = queue[head]
        head += 1
        if pulse {
            high += 1
            if name == feeder && firstHigh[source] == nil { firstHigh[source] = press }
        } else {
            low += 1
        }

        guard let type = types[name] else { continue }  // An untyped module, like output

        var newPulse = pulse
        if type == "%" {
            if pulse { continue }
            flipFlops[name]!.toggle()
            newPulse = flipFlops[name]!
        } else if type == "&" {
            memory[name]![source] = pulse
            newPulse = !memory[name]!.values.allSatisfy { $0 }
        }

        for target in destinations[name]! {
            queue.append((name, target, newPulse))
        }
    }
    return (low, high)
}

var totalLow = 0
var totalHigh = 0
for press in 1...1000 {
    let (low, high) = pushButton(press)
    totalLow += low
    totalHigh += high
}

let part1Res = totalLow * totalHigh

// The examples have no rx module
var part2Res = 0
if let feeder = feeder {
    var press = 1000
    while firstHigh.count < memory[feeder]!.count {
        press += 1
        _ = pushButton(press)
    }
    part2Res = firstHigh.values.reduce(1) { $0 / gcd($0, $1) * $1 }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
