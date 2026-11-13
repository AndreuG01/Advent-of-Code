package main

import (
	"fmt"
	"os"
	"regexp"
	"sort"
	"strconv"
	"strings"
)

func total(minutes *[60]int) int {
	res := 0
	for _, count := range minutes {
		res += count
	}
	return res
}

// The largest count and the first minute that has it
func favourite(minutes *[60]int) (int, int) {
	best := 0
	for m, count := range minutes {
		if count > minutes[best] {
			best = m
		}
	}
	return minutes[best], best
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

	// The timestamps sort as plain text, so sorting the lines puts them in order
	lines := strings.Split(fileContent, "\n")
	sort.Strings(lines)

	// asleep[guard][minute] = how many days the guard slept during that minute
	asleep := map[int]*[60]int{}
	guards := []int{} // in the order they were first seen asleep
	guardId := regexp.MustCompile(`#(\d+)`)
	guard := 0
	fellAsleep := 0
	for _, line := range lines {
		minute, _ := strconv.Atoi(line[15:17])
		if strings.Contains(line, "Guard") {
			guard, _ = strconv.Atoi(guardId.FindStringSubmatch(line)[1])
		} else if strings.Contains(line, "falls asleep") {
			fellAsleep = minute
		} else {
			if asleep[guard] == nil {
				asleep[guard] = &[60]int{}
				guards = append(guards, guard)
			}
			for m := fellAsleep; m < minute; m++ {
				asleep[guard][m]++
			}
		}
	}

	// Strategy 1: the guard who sleeps the most, and their favourite minute
	sleepiest := guards[0]
	for _, g := range guards {
		if total(asleep[g]) > total(asleep[sleepiest]) {
			sleepiest = g
		}
	}
	_, minute := favourite(asleep[sleepiest])
	part1Res = sleepiest * minute

	// Strategy 2: the guard who sleeps the most on the same minute
	steadiest := guards[0]
	for _, g := range guards {
		gCount, _ := favourite(asleep[g])
		bestCount, _ := favourite(asleep[steadiest])
		if gCount > bestCount {
			steadiest = g
		}
	}
	_, minute = favourite(asleep[steadiest])
	part2Res = steadiest * minute

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
