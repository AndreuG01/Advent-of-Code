package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func highScore(numPlayers int, lastMarble int) int {
	// The circle is a linked list kept in two arrays, indexed by marble
	next := make([]int32, lastMarble+1)
	prev := make([]int32, lastMarble+1)
	scores := make([]int, numPlayers)
	current := int32(0)
	for marble := 1; marble <= lastMarble; marble++ {
		if marble%23 == 0 {
			removed := current
			for i := 0; i < 7; i++ {
				removed = prev[removed]
			}
			scores[marble%numPlayers] += marble + int(removed)
			next[prev[removed]] = next[removed]
			prev[next[removed]] = prev[removed]
			current = next[removed]
		} else {
			left := next[current]
			right := next[left]
			next[left] = int32(marble)
			prev[marble] = left
			next[marble] = right
			prev[right] = int32(marble)
			current = int32(marble)
		}
	}

	best := 0
	for _, score := range scores {
		best = max(best, score)
	}
	return best
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	// e.g. "10 players; last marble is worth 1618 points"
	words := strings.Split(fileContent, " ")
	numPlayers, _ := strconv.Atoi(words[0])
	lastMarble, _ := strconv.Atoi(words[6])

	part1Res := highScore(numPlayers, lastMarble)
	part2Res := highScore(numPlayers, lastMarble*100)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
