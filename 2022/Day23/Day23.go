package main

import (
	"fmt"
	"os"
	"strings"
)

type Elf struct{ row, column int }

// N, S, W, E, each with the three positions it needs free
var directions = [][3]Elf{
	{{-1, -1}, {-1, 0}, {-1, 1}},
	{{1, -1}, {1, 0}, {1, 1}},
	{{-1, -1}, {0, -1}, {1, -1}},
	{{-1, 1}, {0, 1}, {1, 1}},
}
var around = []Elf{{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}}

var elves = map[Elf]bool{}

func anyElf(elf Elf, positions []Elf) bool {
	for _, position := range positions {
		if elves[Elf{elf.row + position.row, elf.column + position.column}] {
			return true
		}
	}
	return false
}

// playRound plays one round. Returns if any elf moved.
func playRound(roundNum int) bool {
	proposals := map[Elf][]Elf{}
	for elf := range elves {
		if !anyElf(elf, around) {
			continue
		}

		for k := 0; k < 4; k++ {
			direction := directions[(roundNum+k)%4]
			if !anyElf(elf, direction[:]) {
				target := Elf{elf.row + direction[1].row, elf.column + direction[1].column}
				proposals[target] = append(proposals[target], elf)
				break
			}
		}
	}

	moved := false
	for target, candidates := range proposals {
		if len(candidates) == 1 {
			delete(elves, candidates[0])
			elves[target] = true
			moved = true
		}
	}
	return moved
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	for row, line := range strings.Split(strings.TrimSpace(string(data)), "\n") {
		for column, char := range line {
			if char == '#' {
				elves[Elf{row, column}] = true
			}
		}
	}

	part1Res := 0
	roundNum := 0
	for playRound(roundNum) {
		roundNum++
		if roundNum == 10 {
			minRow, maxRow, minColumn, maxColumn := 1<<30, -(1 << 30), 1<<30, -(1 << 30)
			for elf := range elves {
				minRow, maxRow = min(minRow, elf.row), max(maxRow, elf.row)
				minColumn, maxColumn = min(minColumn, elf.column), max(maxColumn, elf.column)
			}
			part1Res = (maxRow-minRow+1)*(maxColumn-minColumn+1) - len(elves)
		}
	}

	part2Res := roundNum + 1

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
