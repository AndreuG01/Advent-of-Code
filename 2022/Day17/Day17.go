package main

import (
	"fmt"
	"os"
	"strings"
)

const wide = 7
const profileRows = 32

// Each rock as its cells, from its bottom left corner
var rocks = [][][2]int{
	{{0, 0}, {1, 0}, {2, 0}, {3, 0}},
	{{1, 0}, {0, 1}, {1, 1}, {2, 1}, {1, 2}},
	{{0, 0}, {1, 0}, {2, 0}, {2, 1}, {2, 2}},
	{{0, 0}, {0, 1}, {0, 2}, {0, 3}},
	{{0, 0}, {1, 0}, {0, 1}, {1, 1}},
}

type Key struct {
	rock, jet int
	profile   string
}

func fits(rock [][2]int, x, y int, chamber []byte) bool {
	for _, cell := range rock {
		cellX := cell[0] + x
		cellY := cell[1] + y
		if cellX < 0 || cellX >= wide || cellY < 0 {
			return false
		}
		if cellY < len(chamber) && chamber[cellY]&(1<<cellX) != 0 {
			return false
		}
	}
	return true
}

func towerHeight(jets string, totalRocks int) int {
	chamber := []byte{} // every row is a bitmask of its cells
	seen := map[Key][2]int{}
	rockNum := 0
	skippedHeight := 0
	jet := 0

	for rockNum < totalRocks {
		rock := rocks[rockNum%5]
		x, y := 2, len(chamber)+3
		for {
			push := -1
			if jets[jet] == '>' {
				push = 1
			}
			jet = (jet + 1) % len(jets)
			if fits(rock, x+push, y, chamber) {
				x += push
			}
			if !fits(rock, x, y-1, chamber) {
				break
			}
			y--
		}
		for _, cell := range rock {
			for len(chamber) <= y+cell[1] {
				chamber = append(chamber, 0)
			}
			chamber[y+cell[1]] |= 1 << (x + cell[0])
		}
		rockNum++

		// Same rock, same jet and same top of the tower: everything repeats from here, so skip whole cycles
		if skippedHeight == 0 && len(chamber) >= profileRows {
			key := Key{rockNum % 5, jet, string(chamber[len(chamber)-profileRows:])}
			if previous, found := seen[key]; found {
				cycleRocks := rockNum - previous[0]
				cycleHeight := len(chamber) - previous[1]
				cycles := (totalRocks - rockNum) / cycleRocks
				rockNum += cycles * cycleRocks
				skippedHeight = cycles * cycleHeight
			} else {
				seen[key] = [2]int{rockNum, len(chamber)}
			}
		}
	}
	return len(chamber) + skippedHeight
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	jets := strings.TrimSpace(string(data))

	part1Res := towerHeight(jets, 2022)
	part2Res := towerHeight(jets, 1000000000000)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
