package main

import (
	"fmt"
	"os"
	"strings"
)

var moves = map[rune][2]int{'U': {-1, 0}, 'D': {1, 0}, 'L': {0, -1}, 'R': {0, 1}}

var squareKeypad = []string{
	"123",
	"456",
	"789",
}

var diamondKeypad = []string{
	"  1  ",
	" 234 ",
	"56789",
	" ABC ",
	"  D  ",
}

func isKey(keypad []string, row, col int) bool {
	return row >= 0 && row < len(keypad) && col >= 0 && col < len(keypad[row]) && keypad[row][col] != ' '
}

func bathroomCode(keypad []string, lines []string) string {
	// Both keypads start on the 5
	row, col := 0, 0
	for i, line := range keypad {
		if strings.Contains(line, "5") {
			row, col = i, strings.Index(line, "5")
		}
	}

	code := ""
	for _, line := range lines {
		for _, move := range line {
			newRow, newCol := row+moves[move][0], col+moves[move][1]
			if isKey(keypad, newRow, newCol) { // moves off the keypad are ignored
				row, col = newRow, newCol
			}
		}
		code += string(keypad[row][col])
	}
	return code
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")

	part1Res := bathroomCode(squareKeypad, lines)
	part2Res := bathroomCode(diamondKeypad, lines)

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
