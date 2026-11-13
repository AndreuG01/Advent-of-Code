package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

// Evaluates from pos to the closing parenthesis.
// Returns the value and the position after it.
// With additionFirst, the sums are kept in value and multiplied at the end
func evaluate(tokens []string, pos int, additionFirst bool) (int, int) {
	product := 1
	value, pos := operand(tokens, pos, additionFirst)
	for pos < len(tokens) && tokens[pos] != ")" {
		right, nextPos := operand(tokens, pos+1, additionFirst)
		if tokens[pos] == "+" {
			value += right
		} else if additionFirst {
			product *= value
			value = right
		} else {
			value *= right
		}
		pos = nextPos
	}
	return product * value, pos
}

func operand(tokens []string, pos int, additionFirst bool) (int, int) {
	if tokens[pos] == "(" {
		value, end := evaluate(tokens, pos+1, additionFirst)
		return value, end + 1 // skip the ")"
	}
	value, _ := strconv.Atoi(tokens[pos])
	return value, pos + 1
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	for _, line := range strings.Split(fileContent, "\n") {
		spaced := strings.ReplaceAll(strings.ReplaceAll(line, "(", "( "), ")", " )")
		tokens := strings.Split(spaced, " ")
		value, _ := evaluate(tokens, 0, false)
		part1Res += value
		value, _ = evaluate(tokens, 0, true)
		part2Res += value
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
