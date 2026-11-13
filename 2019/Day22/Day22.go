package main

import (
	"fmt"
	"math/bits"
	"os"
	"strconv"
	"strings"
)

func readInput(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

var fileContent string

// The product of two numbers below the deck size doesn't fit in 64 bits
func mulMod(a uint64, b uint64, size uint64) uint64 {
	high, low := bits.Mul64(a, b)
	_, remainder := bits.Div64(high, low, size)
	return remainder
}

func powMod(base uint64, exponent uint64, size uint64) uint64 {
	result := uint64(1)
	for exponent > 0 {
		if exponent%2 == 1 {
			result = mulMod(result, base, size)
		}
		base = mulMod(base, base, size)
		exponent /= 2
	}
	return result
}

func shuffle(size uint64) (uint64, uint64) {
	// A shuffle moves the card at position p to (a * p + b) % size
	a, b := uint64(1), uint64(0)
	for _, line := range strings.Split(fileContent, "\n") {
		fields := strings.Split(line, " ")
		number, _ := strconv.ParseInt(fields[len(fields)-1], 10, 64)
		value := uint64((number%int64(size) + int64(size)) % int64(size))
		if line == "deal into new stack" {
			a = (size - a) % size
			b = (2*size - b - 1) % size
		} else if strings.HasPrefix(line, "cut") {
			b = (b + size - value) % size
		} else {
			a = mulMod(a, value, size)
			b = mulMod(b, value, size)
		}
	}
	return a, b
}

func repeat(a uint64, b uint64, times uint64, size uint64) (uint64, uint64) {
	// Same as modular exponentiation: applying the shuffle to itself doubles it
	resultA, resultB := uint64(1), uint64(0)
	for times > 0 {
		if times%2 == 1 {
			resultA, resultB = mulMod(resultA, a, size), (mulMod(resultB, a, size)+b)%size
		}
		a, b = mulMod(a, a, size), (mulMod(a, b, size)+b)%size
		times /= 2
	}
	return resultA, resultB
}

func main() {
	fileContent = readInput(os.Args[1])

	size := uint64(10007)
	a, b := shuffle(size)
	part1Res := (a*2019 + b) % size

	// Which card ends at position 2020: undo a * p + b.
	// The size is prime, so a^(size - 2) is the inverse of a
	size = 119315717514047
	a, b = shuffle(size)
	a, b = repeat(a, b, 101741582076661, size)
	part2Res := mulMod((2020+size-b)%size, powMod(a, size-2, size), size)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
