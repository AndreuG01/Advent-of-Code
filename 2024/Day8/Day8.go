package main

import (
	"fmt"
	"os"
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

func inBounds(x, y, maxX, maxY int) bool {
	return x >= 0 && x <= maxX && y >= 0 && y <= maxY
}

func main() {
	fileContent := readLines(os.Args[1])

	antennas := map[byte][][2]int{}
	maxX := len(fileContent) - 1
	maxY := len(fileContent[0]) - 1
	for x := 0; x <= maxX; x++ {
		for y := 0; y <= maxY; y++ {
			if fileContent[x][y] != '.' {
				antennas[fileContent[x][y]] = append(antennas[fileContent[x][y]], [2]int{x, y})
			}
		}
	}

	numGenerate := len(fileContent)
	antinodes1 := map[[2]int]bool{}
	antinodes2 := map[[2]int]bool{}
	for _, vals := range antennas {
		for i := range vals {
			for j := i + 1; j < len(vals); j++ {
				x1, y1 := vals[i][0], vals[i][1]
				x2, y2 := vals[j][0], vals[j][1]
				offsetX, offsetY := x2-x1, y2-y1

				if inBounds(x1-offsetX, y1-offsetY, maxX, maxY) {
					antinodes1[[2]int{x1 - offsetX, y1 - offsetY}] = true
				}
				if inBounds(x2+offsetX, y2+offsetY, maxX, maxY) {
					antinodes1[[2]int{x2 + offsetX, y2 + offsetY}] = true
				}

				for t := 0; t < numGenerate; t++ {
					tmp1X, tmp1Y := x1-offsetX*t, y1-offsetY*t
					tmp2X, tmp2Y := x2+offsetX*t, y2+offsetY*t
					if inBounds(tmp1X, tmp1Y, maxX, maxY) {
						antinodes2[[2]int{tmp1X, tmp1Y}] = true
					}
					if inBounds(tmp2X, tmp2Y, maxX, maxY) {
						antinodes2[[2]int{tmp2X, tmp2Y}] = true
					}
				}
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", len(antinodes1))
	fmt.Printf("Part 2 res: %d\n", len(antinodes2))
}
