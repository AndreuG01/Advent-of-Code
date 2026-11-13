package main

import (
	"fmt"
	"os"
	"slices"
	"strconv"
	"strings"
)

func score(deck []int) int {
	res := 0
	for i, card := range deck {
		res += (len(deck) - i) * card
	}
	return res
}

// Both decks as a string, to remember the rounds already played.
// A card is never 0, so 0 separates the decks
func state(deck1 []int, deck2 []int) string {
	key := make([]byte, 0, len(deck1)+len(deck2)+1)
	for _, card := range deck1 {
		key = append(key, byte(card))
	}
	key = append(key, 0)
	for _, card := range deck2 {
		key = append(key, byte(card))
	}
	return string(key)
}

// Returns the winner and their deck
func recursiveCombat(deck1 []int, deck2 []int) (int, []int) {
	deck1, deck2 = slices.Clone(deck1), slices.Clone(deck2)
	seen := map[string]bool{}
	for len(deck1) > 0 && len(deck2) > 0 {
		current := state(deck1, deck2)
		if seen[current] {
			return 1, deck1
		}
		seen[current] = true

		card1, card2 := deck1[0], deck2[0]
		deck1, deck2 = deck1[1:], deck2[1:]
		winner := 2
		if len(deck1) >= card1 && len(deck2) >= card2 {
			winner, _ = recursiveCombat(deck1[:card1], deck2[:card2])
		} else if card1 > card2 {
			winner = 1
		}

		if winner == 1 {
			deck1 = append(deck1, card1, card2)
		} else {
			deck2 = append(deck2, card2, card1)
		}
	}
	if len(deck1) > 0 {
		return 1, deck1
	}
	return 2, deck2
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	players := [][]int{}
	for _, block := range strings.Split(fileContent, "\n\n") {
		player := []int{}
		for _, line := range strings.Split(block, "\n")[1:] {
			card, _ := strconv.Atoi(line)
			player = append(player, card)
		}
		players = append(players, player)
	}

	deck1, deck2 := slices.Clone(players[0]), slices.Clone(players[1])
	for len(deck1) > 0 && len(deck2) > 0 {
		card1, card2 := deck1[0], deck2[0]
		deck1, deck2 = deck1[1:], deck2[1:]
		if card1 > card2 {
			deck1 = append(deck1, card1, card2)
		} else {
			deck2 = append(deck2, card2, card1)
		}
	}
	part1Res := score(deck1) + score(deck2) // one of them is empty

	_, winnerDeck := recursiveCombat(players[0], players[1])
	part2Res := score(winnerDeck)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
