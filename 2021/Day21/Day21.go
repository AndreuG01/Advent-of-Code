package main

import (
	"fmt"
	"os"
	"strconv"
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

// How many of the 27 ways of rolling three times give each total, starting at total 3
var rollWays = []int{1, 3, 6, 7, 6, 3, 1}

var cache = map[[4]int][2]int{}

func countWins(position int, score int, otherPosition int, otherScore int) (int, int) {
	// Returns the universes won by (the player about to move, the other player)
	key := [4]int{position, score, otherPosition, otherScore}
	if known, found := cache[key]; found {
		return known[0], known[1]
	}
	wins := 0
	otherWins := 0
	for i, ways := range rollWays {
		newPosition := (position + i + 3) % 10
		newScore := score + newPosition + 1
		if newScore >= 21 {
			wins += ways
		} else {
			nextOther, nextWins := countWins(otherPosition, otherScore, newPosition, newScore)
			wins += ways * nextWins
			otherWins += ways * nextOther
		}
	}
	cache[key] = [2]int{wins, otherWins}
	return wins, otherWins
}

func main() {
	fileContent := readLines(os.Args[1])

	// From 0 to 9, so it can wrap with %
	start := []int{}
	for _, line := range fileContent {
		value, _ := strconv.Atoi(strings.Split(line, ": ")[1])
		start = append(start, value-1)
	}

	positions := []int{start[0], start[1]}
	scores := []int{0, 0}
	rolls := 0
	player := 0
	part1Res := 0
	for {
		total := 0
		for i := 0; i < 3; i++ {
			total += rolls%100 + 1
			rolls++
		}
		positions[player] = (positions[player] + total) % 10
		scores[player] += positions[player] + 1
		if scores[player] >= 1000 {
			part1Res = scores[1-player] * rolls
			break
		}
		player = 1 - player
	}

	firstWins, secondWins := countWins(start[0], 0, start[1], 0)
	part2Res := max(firstWins, secondWins)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
