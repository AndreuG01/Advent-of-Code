package main

import (
	"fmt"
	"os"
	"regexp"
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

// Number of presses of each button, or (0, 0) if the prize can't be reached with whole presses
func solve(a1, b1, a2, b2, A, B int) (int, int) {
	top := b1*B - b2*A
	bottom := b1*a2 - b2*a1
	if top%bottom != 0 {
		return 0, 0
	}
	x := top / bottom
	if (A-a1*x)%b1 != 0 {
		return 0, 0
	}
	return x, (A - a1*x) / b1
}

var number = regexp.MustCompile(`[+=](\d+)`)

// The two numbers of a line, the ones after a '+' or '='
func readValues(line string) (int, int) {
	matches := number.FindAllStringSubmatch(line, -1)
	first, _ := strconv.Atoi(matches[0][1])
	second, _ := strconv.Atoi(matches[1][1])
	return first, second
}

func main() {
	fileContent := readLines(os.Args[1])

	part1Res := 0
	part2Res := 0
	for i := 0; i+2 < len(fileContent); i += 4 {
		a1, a2 := readValues(fileContent[i])
		b1, b2 := readValues(fileContent[i+1])
		A, B := readValues(fileContent[i+2])

		x, y := solve(a1, b1, a2, b2, A, B)
		part1Res += x*3 + y
		newX, newY := solve(a1, b1, a2, b2, A+10000000000000, B+10000000000000)
		part2Res += newX*3 + newY
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
