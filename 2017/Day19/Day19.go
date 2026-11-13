package main

import (
	"fmt"
	"os"
	"strings"
)

var diagram []string

func tile(row int, col int) byte {
	if row >= 0 && row < len(diagram) && col >= 0 && col < len(diagram[row]) {
		return diagram[row][col]
	}
	return ' '
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	// No TrimSpace here: the spaces at the start of the first line matter
	diagram = strings.Split(strings.TrimRight(string(data), "\n"), "\n")

	part2Res := 0

	row := 0
	col := strings.IndexByte(diagram[0], '|')
	dRow := 1
	dCol := 0
	letters := []byte{}
	for tile(row, col) != ' ' {
		current := tile(row, col)
		if current >= 'A' && current <= 'Z' || current >= 'a' && current <= 'z' {
			letters = append(letters, current)
		} else if current == '+' {
			// Turn left or right, whichever side has a line
			if tile(row+dCol, col+dRow) != ' ' {
				dRow, dCol = dCol, dRow
			} else {
				dRow, dCol = -dCol, -dRow
			}
		}
		row += dRow
		col += dCol
		part2Res++
	}

	part1Res := string(letters)

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
