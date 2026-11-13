package main

import (
	"fmt"
	"math/rand"
	"os"
	"strings"
)

type Rule struct{ source, target string }

func fewestSteps(molecule string, replacements []Rule) int {
	// Work backwards from the molecule to "e". Every way down takes the same number
	// of steps, but a greedy path can get stuck, so restart with a new order if it does
	rules := append([]Rule{}, replacements...)
	for {
		rand.Shuffle(len(rules), func(i, j int) { rules[i], rules[j] = rules[j], rules[i] })
		curr := molecule
		steps := 0
		changed := true
		for curr != "e" && changed {
			changed = false
			for _, rule := range rules {
				if strings.Contains(curr, rule.target) {
					curr = strings.Replace(curr, rule.target, rule.source, 1)
					steps++
					changed = true
					break
				}
			}
		}
		if curr == "e" {
			return steps
		}
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	sections := strings.Split(strings.TrimSpace(string(data)), "\n\n")
	molecule := sections[1]

	replacements := []Rule{}
	for _, line := range strings.Split(sections[0], "\n") {
		sides := strings.Split(line, " => ")
		replacements = append(replacements, Rule{sides[0], sides[1]})
	}

	molecules := map[string]bool{}
	for _, rule := range replacements {
		for i := 0; i+len(rule.source) <= len(molecule); i++ {
			if strings.HasPrefix(molecule[i:], rule.source) {
				molecules[molecule[:i]+rule.target+molecule[i+len(rule.source):]] = true
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", len(molecules))
	fmt.Printf("Part 2 res: %d\n", fewestSteps(molecule, replacements))
}
