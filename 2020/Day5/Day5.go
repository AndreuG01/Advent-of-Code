package main

import (
	"fmt"
	"os"
	"strings"
)

func seatId(boardingPass string) int {
	// Each letter halves the range, so the pass is just a binary number
	// and row * 8 + column is that same number
	res := 0
	for _, char := range boardingPass {
		res *= 2
		if char == 'B' || char == 'R' {
			res++
		}
	}
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part2Res := 0

	seats := map[int]bool{}
	lowest, highest := 1<<30, 0
	for _, line := range strings.Split(fileContent, "\n") {
		seat := seatId(line)
		seats[seat] = true
		lowest = min(lowest, seat)
		highest = max(highest, seat)
	}

	part1Res := highest

	for seat := lowest; seat < highest; seat++ {
		if !seats[seat] && seats[seat-1] && seats[seat+1] {
			part2Res = seat
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
