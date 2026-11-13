package main

import (
	"fmt"
	"os"
	"strings"
)

// A value of -1 means there is no reflection
type Reflection struct {
	vertical, horizontal int
}

var noReflection = Reflection{-1, -1}

func transpose(pattern [][]byte) [][]byte {
	res := make([][]byte, len(pattern[0]))
	for j := range res {
		res[j] = make([]byte, len(pattern))
		for i := range pattern {
			res[j][i] = pattern[i][j]
		}
	}
	return res
}

func verticalReflection(pattern [][]byte, col int) bool {
	numCols := len(pattern[0])
	for _, row := range pattern {
		for j := 0; j < numCols; j++ {
			symCol := col*2 + 1 - j
			if 0 <= symCol && symCol < numCols && row[j] != row[symCol] {
				return false
			}
		}
	}
	return true
}

func findReflection(pattern [][]byte, avoid int) int {
	for col := 0; col < len(pattern[0])-1; col++ {
		if col != avoid && verticalReflection(pattern, col) {
			return col
		}
	}
	return -1
}

func processPattern(pattern [][]byte, avoid Reflection) Reflection {
	return Reflection{findReflection(pattern, avoid.vertical), findReflection(transpose(pattern), avoid.horizontal)}
}

func computeScore(pat Reflection) int {
	if pat.vertical >= 0 {
		return pat.vertical + 1
	}
	if pat.horizontal >= 0 {
		return (pat.horizontal + 1) * 100
	}
	return 0
}

func processPattern2(pattern [][]byte) int {
	pat := processPattern(pattern, noReflection)

	for i := range pattern {
		for j := range pattern[0] {
			original := pattern[i][j]
			if original == '.' {
				pattern[i][j] = '#'
			} else {
				pattern[i][j] = '.'
			}

			pat2 := processPattern(pattern, pat)
			pattern[i][j] = original
			if pat2 != noReflection {
				return computeScore(pat2)
			}
		}
	}
	return 0
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	part1Res := 0
	part2Res := 0

	for _, block := range strings.Split(strings.TrimSpace(string(data)), "\n\n") {
		pattern := [][]byte{}
		for _, line := range strings.Split(block, "\n") {
			pattern = append(pattern, []byte(line))
		}
		part1Res += computeScore(processPattern(pattern, noReflection))
		part2Res += processPattern2(pattern)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
