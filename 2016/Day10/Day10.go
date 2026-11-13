package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type target struct {
	kind   string
	number int
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	// The chips part 1 asks about: the example uses other values
	wanted := [2]int{17, 61}
	if strings.Contains(os.Args[1], "example") {
		wanted = [2]int{2, 5}
	}

	chips := map[string]map[int][]int{"bot": {}, "output": {}}
	rules := map[int][2]target{}
	for _, line := range strings.Split(fileContent, "\n") {
		words := strings.Split(line, " ")
		if words[0] == "value" {
			// e.g. "value 5 goes to bot 2"
			value, _ := strconv.Atoi(words[1])
			bot, _ := strconv.Atoi(words[5])
			chips["bot"][bot] = append(chips["bot"][bot], value)
		} else {
			// e.g. "bot 2 gives low to bot 1 and high to output 0"
			bot, _ := strconv.Atoi(words[1])
			low, _ := strconv.Atoi(words[6])
			high, _ := strconv.Atoi(words[11])
			rules[bot] = [2]target{{words[5], low}, {words[10], high}}
		}
	}

	// Only a bot holding two chips can act, and each bot does so exactly once
	ready := []int{}
	for bot, held := range chips["bot"] {
		if len(held) == 2 {
			ready = append(ready, bot)
		}
	}
	for len(ready) > 0 {
		bot := ready[len(ready)-1]
		ready = ready[:len(ready)-1]
		held := chips["bot"][bot]
		low, high := min(held[0], held[1]), max(held[0], held[1])
		chips["bot"][bot] = nil
		if [2]int{low, high} == wanted {
			part1Res = bot
		}

		for i, value := range []int{low, high} {
			next := rules[bot][i]
			chips[next.kind][next.number] = append(chips[next.kind][next.number], value)
			if next.kind == "bot" && len(chips["bot"][next.number]) == 2 {
				ready = append(ready, next.number)
			}
		}
	}

	part2Res = chips["output"][0][0] * chips["output"][1][0] * chips["output"][2][0]

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
