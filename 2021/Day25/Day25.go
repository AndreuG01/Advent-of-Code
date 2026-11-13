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

func moveHerd(seaFloor [][]byte, herd byte, rowStep int, columnStep int) bool {
	// Moves everybody of one herd at once. Returns if anybody moved.
	numRows := len(seaFloor)
	numColumns := len(seaFloor[0])
	moves := [][4]int{}
	for i := 0; i < numRows; i++ {
		for j := 0; j < numColumns; j++ {
			nextRow := (i + rowStep) % numRows
			nextColumn := (j + columnStep) % numColumns
			if seaFloor[i][j] == herd && seaFloor[nextRow][nextColumn] == '.' {
				moves = append(moves, [4]int{i, j, nextRow, nextColumn})
			}
		}
	}
	for _, move := range moves {
		seaFloor[move[0]][move[1]] = '.'
		seaFloor[move[2]][move[3]] = herd
	}
	return len(moves) > 0
}

func main() {
	fileContent := readLines(os.Args[1])

	seaFloor := [][]byte{}
	for _, line := range fileContent {
		seaFloor = append(seaFloor, []byte(line))
	}

	part1Res := 1
	part2Res := 0 // Day 25 has no puzzle for part 2

	for {
		movedEast := moveHerd(seaFloor, '>', 0, 1)
		movedSouth := moveHerd(seaFloor, 'v', 1, 0)
		if !movedEast && !movedSouth {
			break
		}
		part1Res++
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
