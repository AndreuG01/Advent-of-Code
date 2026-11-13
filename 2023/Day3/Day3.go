package main

import (
	"fmt"
	"os"
	"strings"
)

func isDigit(c byte) bool {
	return c >= '0' && c <= '9'
}

func isPart(c byte) bool {
	return c != '.' && !isDigit(c)
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	numRows := len(fileContent)
	numCols := len(fileContent[0])

	part1Res := 0
	part2Res := 0
	gearInfo := map[int][]int{}

	for i, line := range fileContent {
		j := 0
		for j < numCols {
			if !isDigit(line[j]) {
				j++
				continue
			}
			start := j
			num := 0
			for j < numCols && isDigit(line[j]) {
				num = num*10 + int(line[j]-'0')
				j++
			}
			end := j - 1

			// Look at every cell around the number
			isPartNumber := false
			for row := i - 1; row <= i+1; row++ {
				for col := start - 1; col <= end+1; col++ {
					if row < 0 || row >= numRows || col < 0 || col >= numCols {
						continue
					}
					if row == i && col >= start && col <= end {
						continue
					}
					sym := fileContent[row][col]
					isPartNumber = isPartNumber || isPart(sym)
					if sym == '*' {
						gearInfo[row*numCols+col] = append(gearInfo[row*numCols+col], num)
					}
				}
			}
			if isPartNumber {
				part1Res += num
			}
		}
	}

	for _, val := range gearInfo {
		if len(val) == 2 {
			part2Res += val[0] * val[1]
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
