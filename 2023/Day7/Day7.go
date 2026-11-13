package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

const strengthPart1 = "23456789TJQKA"
const strengthPart2 = "J23456789TQKA"

type Occurrence struct {
	letter byte
	amount int
}

type Hand struct {
	cards string
	score int
}

func occurencesHand(handStr string) []Occurrence {
	handMap := []Occurrence{}
	for i := 0; i < len(handStr); i++ {
		found := false
		for j := range handMap {
			if handMap[j].letter == handStr[i] {
				handMap[j].amount++
				found = true
			}
		}
		if !found {
			handMap = append(handMap, Occurrence{handStr[i], 1})
		}
	}

	// Sort letters based on their occurrences
	sort.SliceStable(handMap, func(a, b int) bool { return handMap[a].amount > handMap[b].amount })
	return handMap
}

func assignJ(handMap []Occurrence) []Occurrence {
	numJ := 0
	for i := range handMap {
		if handMap[i].letter == 'J' {
			numJ = handMap[i].amount
			handMap[i].amount = 0
		}
	}

	if handMap[0].letter == 'J' && len(handMap) > 1 {
		handMap[1].amount += numJ
	} else {
		handMap[0].amount += numJ
	}
	return handMap
}

func countWith(handMap []Occurrence, amount int) int {
	res := 0
	for _, elem := range handMap {
		if elem.amount == amount {
			res++
		}
	}
	return res
}

func assignScore(handMap []Occurrence) int {
	switch {
	case countWith(handMap, 5) > 0:
		return 6 // Five of a kind
	case countWith(handMap, 4) > 0:
		return 5 // Four of a kind
	case countWith(handMap, 3) > 0 && countWith(handMap, 2) > 0:
		return 4 // Full house
	case countWith(handMap, 3) > 0:
		return 3 // Three of a kind
	case countWith(handMap, 2) == 2:
		return 2 // Two pair
	case countWith(handMap, 2) > 0:
		return 1 // One pair
	}
	return 0 // High card
}

// The strongest hand goes first
func sortHands(hands []Hand, strength string) {
	sort.SliceStable(hands, func(a, b int) bool {
		if hands[a].score != hands[b].score {
			return hands[a].score > hands[b].score
		}
		for i := range hands[a].cards {
			cardA := strings.IndexByte(strength, hands[a].cards[i])
			cardB := strings.IndexByte(strength, hands[b].cards[i])
			if cardA != cardB {
				return cardA > cardB
			}
		}
		return false
	})
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")

	handScoresPart1 := []Hand{}
	handScoresPart2 := []Hand{}
	bids := map[string]int{}

	for _, line := range lines {
		hand, bid, _ := strings.Cut(line, " ")
		bids[hand], _ = strconv.Atoi(bid)
		handScoresPart1 = append(handScoresPart1, Hand{hand, assignScore(occurencesHand(hand))})
		handScoresPart2 = append(handScoresPart2, Hand{hand, assignScore(assignJ(occurencesHand(hand)))})
	}

	sortHands(handScoresPart1, strengthPart1)
	sortHands(handScoresPart2, strengthPart2)

	totalCards := len(handScoresPart1)
	part1Res := 0
	part2Res := 0
	for i := 0; i < totalCards; i++ {
		part1Res += bids[handScoresPart1[i].cards] * (totalCards - i)
		part2Res += bids[handScoresPart2[i].cards] * (totalCards - i)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
