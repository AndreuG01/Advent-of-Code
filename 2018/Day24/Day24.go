package main

import (
	"fmt"
	"os"
	"regexp"
	"slices"
	"sort"
	"strconv"
	"strings"
)

var fileContent string

var number = regexp.MustCompile(`\d+`)
var damageWord = regexp.MustCompile(`(\w+) damage`)
var traitsText = regexp.MustCompile(`\((.*)\)`)

type Group struct {
	army                          string
	units, hp, damage, initiative int
	damageType                    string
	weak, immune                  []string
}

func newGroup(army string, line string) *Group {
	values := []int{}
	for _, text := range number.FindAllString(line, -1) {
		value, _ := strconv.Atoi(text)
		values = append(values, value)
	}
	group := &Group{army: army, units: values[0], hp: values[1], damage: values[2], initiative: values[3]}
	group.damageType = damageWord.FindStringSubmatch(line)[1]
	if traits := traitsText.FindStringSubmatch(line); traits != nil {
		for _, trait := range strings.Split(traits[1], "; ") {
			parts := strings.Split(trait, " to ")
			if parts[0] == "weak" {
				group.weak = strings.Split(parts[1], ", ")
			} else {
				group.immune = strings.Split(parts[1], ", ")
			}
		}
	}
	return group
}

func (group *Group) effectivePower() int {
	return group.units * group.damage
}

func (group *Group) damageTo(other *Group) int {
	if slices.Contains(other.immune, group.damageType) {
		return 0
	}
	if slices.Contains(other.weak, group.damageType) {
		return 2 * group.effectivePower()
	}
	return group.effectivePower()
}

func readGroups(boost int) []*Group {
	groups := []*Group{}
	for _, block := range strings.Split(fileContent, "\n\n") {
		lines := strings.Split(block, "\n")
		army := strings.TrimRight(lines[0], ":")
		for _, line := range lines[1:] {
			group := newGroup(army, line)
			if army == "Immune System" {
				group.damage += boost
			}
			groups = append(groups, group)
		}
	}
	return groups
}

func bothArmies(groups []*Group) bool {
	for _, group := range groups {
		if group.army != groups[0].army {
			return true
		}
	}
	return false
}

// Returns (the winning army, or "" if nobody can win, and its units left)
func fight(boost int) (string, int) {
	groups := readGroups(boost)
	for bothArmies(groups) {
		// Target selection
		targets := map[*Group]*Group{}
		chosen := map[*Group]bool{}
		order := slices.Clone(groups)
		sort.SliceStable(order, func(i, j int) bool {
			if order[i].effectivePower() != order[j].effectivePower() {
				return order[i].effectivePower() > order[j].effectivePower()
			}
			return order[i].initiative > order[j].initiative
		})
		for _, group := range order {
			var target *Group
			for _, other := range groups {
				if other.army == group.army || chosen[other] || group.damageTo(other) == 0 {
					continue
				}
				if target == nil {
					target = other
					continue
				}
				current := []int{group.damageTo(target), target.effectivePower(), target.initiative}
				option := []int{group.damageTo(other), other.effectivePower(), other.initiative}
				if slices.Compare(option, current) > 0 {
					target = other
				}
			}
			if target != nil {
				targets[group] = target
				chosen[target] = true
			}
		}

		// Attacking
		killed := 0
		order = slices.Clone(groups)
		sort.SliceStable(order, func(i, j int) bool { return order[i].initiative > order[j].initiative })
		for _, group := range order {
			target, hasTarget := targets[group]
			if group.units > 0 && hasTarget {
				losses := min(group.damageTo(target)/target.hp, target.units)
				target.units -= losses
				killed += losses
			}
		}

		// Neither side can hurt the other any more
		if killed == 0 {
			return "", 0
		}

		alive := []*Group{}
		for _, group := range groups {
			if group.units > 0 {
				alive = append(alive, group)
			}
		}
		groups = alive
	}

	units := 0
	for _, group := range groups {
		units += group.units
	}
	return groups[0].army, units
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent = strings.TrimSpace(string(data))

	part2Res := 0

	_, part1Res := fight(0)

	boost := 1
	for {
		winner, units := fight(boost)
		if winner == "Immune System" {
			part2Res = units
			break
		}
		boost++
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
