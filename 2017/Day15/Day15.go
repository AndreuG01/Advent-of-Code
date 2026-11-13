package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readInput() string {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

const factorA = 16807
const factorB = 48271
const divisor = 2147483647
const lowBits = 0xFFFF

func main() {
	lines := strings.Split(readInput(), "\n")
	wordsA := strings.Fields(lines[0])
	wordsB := strings.Fields(lines[1])
	startA, _ := strconv.Atoi(wordsA[len(wordsA)-1])
	startB, _ := strconv.Atoi(wordsB[len(wordsB)-1])

	part1Res := 0
	part2Res := 0

	a := startA
	b := startB
	for i := 0; i < 40_000_000; i++ {
		a = a * factorA % divisor
		b = b * factorB % divisor
		if a&lowBits == b&lowBits {
			part1Res++
		}
	}

	// Part 2: each generator only hands over multiples of 4 and 8
	a = startA
	b = startB
	for i := 0; i < 5_000_000; i++ {
		a = a * factorA % divisor
		for a%4 != 0 {
			a = a * factorA % divisor
		}
		b = b * factorB % divisor
		for b%8 != 0 {
			b = b * factorB % divisor
		}
		if a&lowBits == b&lowBits {
			part2Res++
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
