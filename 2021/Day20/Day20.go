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

func countLit(image [][]bool) int {
	count := 0
	for _, row := range image {
		for _, pixel := range row {
			if pixel {
				count++
			}
		}
	}
	return count
}

func main() {
	fileContent := readLines(os.Args[1])

	// The algorithm can be split over several lines, up to the first empty line
	separator := 0
	for fileContent[separator] != "" {
		separator++
	}
	algorithm := strings.Join(fileContent[:separator], "")
	image := [][]bool{}
	for _, line := range fileContent[separator+1:] {
		row := []bool{}
		for _, char := range line {
			row = append(row, char == '#')
		}
		image = append(image, row)
	}

	// The infinite outside is all the same pixel, but it can change on every step
	outside := false

	part1Res := 0
	for step := 0; step < 50; step++ {
		rows := len(image)
		columns := len(image[0])
		enhanced := make([][]bool, rows+2)
		for i := range enhanced {
			enhanced[i] = make([]bool, columns+2)
			for j := range enhanced[i] {
				index := 0
				for row := i - 2; row <= i; row++ {
					for column := j - 2; column <= j; column++ {
						pixel := outside
						if row >= 0 && row < rows && column >= 0 && column < columns {
							pixel = image[row][column]
						}
						index *= 2
						if pixel {
							index++
						}
					}
				}
				enhanced[i][j] = algorithm[index] == '#'
			}
		}
		if outside {
			outside = algorithm[511] == '#'
		} else {
			outside = algorithm[0] == '#'
		}
		image = enhanced
		if step == 1 {
			part1Res = countLit(image)
		}
	}

	part2Res := countLit(image)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
