package main

import (
	"fmt"
	"math"
	"os"
	"strconv"
	"strings"
)

func readText(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimRight(string(data), " \t\r\n")
}

func readLines(path string) []string {
	return strings.Split(readText(path), "\n")
}

type Keypad map[byte][2]int

// (row, col) of every button; ' ' marks the gap the arms must never point at
var numericKeypad = Keypad{
	'7': {0, 0}, '8': {0, 1}, '9': {0, 2},
	'4': {1, 0}, '5': {1, 1}, '6': {1, 2},
	'1': {2, 0}, '2': {2, 1}, '3': {2, 2},
	' ': {3, 0}, '0': {3, 1}, 'A': {3, 2},
}
var directionalKeypad = Keypad{
	' ': {0, 0}, '^': {0, 1}, 'A': {0, 2},
	'<': {1, 0}, 'v': {1, 1}, '>': {1, 2},
}

func repeated(char string, times int) string {
	if times < 0 {
		times = -times
	}
	return strings.Repeat(char, times)
}

func candidateMoves(keypad Keypad, start, end byte) []string {
	// Changing direction as few times as possible is always best, so only try
	// all horizontal moves then all vertical ones, or the other way round,
	// skipping whichever order would sweep the arm over the gap
	r1, c1 := keypad[start][0], keypad[start][1]
	r2, c2 := keypad[end][0], keypad[end][1]
	horizontalChar, verticalChar := "<", "^"
	if c2 > c1 {
		horizontalChar = ">"
	}
	if r2 > r1 {
		verticalChar = "v"
	}
	horizontal := repeated(horizontalChar, c2-c1)
	vertical := repeated(verticalChar, r2-r1)
	gap := keypad[' ']

	var moves []string
	if [2]int{r1, c2} != gap {
		moves = append(moves, horizontal+vertical+"A")
	}
	if [2]int{r2, c1} != gap {
		moves = append(moves, vertical+horizontal+"A")
	}
	return moves
}

type CacheKey struct {
	sequence string
	robots   int
}

var cache = map[CacheKey]int{}

// Fewest presses on my own keypad needed for the robot `robots` levels away to
// type `sequence`. Every arm starts on A and goes back to A after each press it
// makes, so each move can be solved independently.
func presses(sequence string, robots int, numeric bool) int {
	if robots == 0 {
		return len(sequence)
	}
	key := CacheKey{sequence, robots}
	if res, found := cache[key]; !numeric && found {
		return res
	}

	keypad := directionalKeypad
	if numeric {
		keypad = numericKeypad
	}
	total := 0
	start := byte('A')
	for i := range sequence {
		end := sequence[i]
		best := math.MaxInt64
		for _, moves := range candidateMoves(keypad, start, end) {
			best = min(best, presses(moves, robots-1, false))
		}
		total += best
		start = end
	}
	if !numeric {
		cache[key] = total
	}
	return total
}

func totalComplexity(codes []string, robots int) int {
	total := 0
	for _, code := range codes {
		value, _ := strconv.Atoi(code[:len(code)-1])
		total += presses(code, robots, true) * value
	}
	return total
}

func main() {
	codes := readLines(os.Args[1])

	// The robot at the door plus the two robots on directional keypads
	fmt.Printf("Part 1 res: %d\n", totalComplexity(codes, 3))
	// Part 2: the robot at the door plus 25 robots on directional keypads
	fmt.Printf("Part 2 res: %d\n", totalComplexity(codes, 26))
}
