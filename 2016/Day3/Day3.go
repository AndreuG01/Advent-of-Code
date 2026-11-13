package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

func isTriangle(a, b, c int) bool {
	sides := []int{a, b, c}
	sort.Ints(sides)
	return sides[0]+sides[1] > sides[2]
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

	rows := [][]int{}
	for _, line := range strings.Split(fileContent, "\n") {
		row := []int{}
		for _, side := range strings.Fields(line) {
			number, _ := strconv.Atoi(side)
			row = append(row, number)
		}
		rows = append(rows, row)
	}

	for _, row := range rows {
		if isTriangle(row[0], row[1], row[2]) {
			part1Res++
		}
	}

	// Part 2: every three rows hold three triangles, one per column
	for i := 0; i < len(rows)-2; i += 3 {
		for col := 0; col < 3; col++ {
			if isTriangle(rows[i][col], rows[i+1][col], rows[i+2][col]) {
				part2Res++
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
