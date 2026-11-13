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

let fileContent = readLines()

func multiply(_ a: Int, _ b: Int, _ size: Int) -> Int {
    // The product doesn't fit in 64 bits
    let product = a.multipliedFullWidth(by: b)
    return size.dividingFullWidth(product).remainder
}

func normal(_ value: Int, _ size: Int) -> Int {
    return (value % size + size) % size
}

func shuffle(_ size: Int) -> (Int, Int) {
    // A shuffle moves the card at position p to (a * p + b) % size
    var a = 1
    var b = 0
    for line in fileContent {
        if line == "deal into new stack" {
            a = normal(-a, size)
            b = normal(-b - 1, size)
        } else {
            let value = Int(line.split(separator: " ").last!)!
            if line.hasPrefix("cut") {
                b = normal(b - value, size)
            } else {
                a = multiply(a, value, size)
                b = multiply(b, value, size)
            }
        }
    }
    return (a, b)
}

func power(_ start: Int, _ exponent: Int, _ size: Int) -> Int {
    var base = start
    var remaining = exponent
    var result = 1
    while remaining > 0 {
        if remaining % 2 == 1 {
            result = multiply(result, base, size)
        }
        base = multiply(base, base, size)
        remaining /= 2
    }
    return result
}

func repeated(_ startA: Int, _ startB: Int, _ count: Int, _ size: Int) -> (Int, Int) {
    // Same as modular exponentiation: applying the shuffle to itself doubles it
    var a = startA
    var b = startB
    var times = count
    var resultA = 1
    var resultB = 0
    while times > 0 {
        if times % 2 == 1 {
            resultA = multiply(resultA, a, size)
            resultB = (multiply(resultB, a, size) + b) % size
        }
        b = (multiply(a, b, size) + b) % size
        a = multiply(a, a, size)
        times /= 2
    }
    return (resultA, resultB)
}

var size = 10007
let (a, b) = shuffle(size)
let part1Res = (a * 2019 + b) % size

// Which card ends at position 2020: undo a * p + b. The size is prime
size = 119315717514047
let (oneA, oneB) = shuffle(size)
let (allA, allB) = repeated(oneA, oneB, 101741582076661, size)
let part2Res = multiply(normal(2020 - allB, size), power(allA, size - 2, size), size)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
