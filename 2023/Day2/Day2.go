package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")
	maxBalls := map[string]int{"red": 12, "green": 13, "blue": 14}

	part1Res := 0
	part2Res := 0

	for _, line := range fileContent {
		game, sets, _ := strings.Cut(line, ":")
		gameId, _ := strconv.Atoi(game[len("Game "):])

		most := map[string]int{}
		valid := true
		for _, items := range strings.FieldsFunc(sets, func(c rune) bool { return c == ';' || c == ',' }) {
			numBallsText, color, _ := strings.Cut(strings.TrimSpace(items), " ")
			numBalls, _ := strconv.Atoi(numBallsText)
			most[color] = max(most[color], numBalls)
			if numBalls > maxBalls[color] {
				valid = false
			}
		}

		if valid {
			part1Res += gameId
		}
		part2Res += most["blue"] * most["green"] * most["red"]
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
