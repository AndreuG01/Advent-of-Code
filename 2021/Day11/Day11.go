package main

import (
	"fmt"
	"os"
	"strings"
)

func readLines(path string) []string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.Split(strings.TrimRight(string(data), "\n"), "\n")
}

const sizeMatrix = 10

type matrix [sizeMatrix][sizeMatrix]int

func flash(values *matrix, flashed *[sizeMatrix][sizeMatrix]bool, row int, column int, flashes int) int {
	if row >= 0 && row < sizeMatrix && column >= 0 && column < sizeMatrix {
		values[row][column]++
		if flashed[row][column] {
			values[row][column] = 0
			return flashes
		}
		if values[row][column] > 9 {
			flashed[row][column] = true
			flashes++
			for _, i := range []int{row + 1, row - 1, row} {
				for _, j := range []int{column, column + 1, column - 1} {
					if i != row || j != column {
						flashes = flash(values, flashed, i, j, flashes)
					}
				}
			}
			values[row][column] = 0
		}
	}
	return flashes
}

func step(values *matrix) int {
	flashed := [sizeMatrix][sizeMatrix]bool{}
	flashes := 0
	// First, we increase the energy value by 1
	for row := 0; row < sizeMatrix; row++ {
		for column := 0; column < sizeMatrix; column++ {
			values[row][column]++
		}
	}
	// We look for flashed octopus
	for row := 0; row < sizeMatrix; row++ {
		for column := 0; column < sizeMatrix; column++ {
			if values[row][column] > 9 {
				flashes += flash(values, &flashed, row, column, 0)
			}
		}
	}
	return flashes
}

func anyAwake(values *matrix) bool {
	for _, row := range values {
		for _, value := range row {
			if value != 0 {
				return true
			}
		}
	}
	return false
}

func main() {
	fileContent := readLines(os.Args[1])

	values := matrix{}
	for i, line := range fileContent {
		for j := range line {
			values[i][j] = int(line[j] - '0')
		}
	}

	part1Res := 0
	part2Res := 0

	// All the octopuses are at 0 when they flash at the same time
	for anyAwake(&values) {
		flashes := step(&values)
		part2Res++
		if part2Res <= 100 {
			part1Res += flashes
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
