package main

import (
	"fmt"
	"os"
	"sort"
	"strings"
)

type food struct {
	ingredients []string
	allergens   []string
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0

	foods := []food{}
	for _, line := range strings.Split(fileContent, "\n") {
		// e.g. "mxmxvkd kfcds sqjhc nhms (contains dairy, fish)"
		ingredients, allergens, _ := strings.Cut(strings.TrimRight(line, ")"), " (contains ")
		foods = append(foods, food{strings.Split(ingredients, " "), strings.Split(allergens, ", ")})
	}

	// An allergen can only be in the ingredients that all its foods share
	candidates := map[string]map[string]bool{}
	for _, current := range foods {
		inFood := map[string]bool{}
		for _, ingredient := range current.ingredients {
			inFood[ingredient] = true
		}
		for _, allergen := range current.allergens {
			if options, ok := candidates[allergen]; ok {
				for ingredient := range options {
					if !inFood[ingredient] {
						delete(options, ingredient)
					}
				}
			} else {
				candidates[allergen] = map[string]bool{}
				for ingredient := range inFood {
					candidates[allergen][ingredient] = true
				}
			}
		}
	}

	dangerous := map[string]bool{}
	for _, options := range candidates {
		for ingredient := range options {
			dangerous[ingredient] = true
		}
	}
	for _, current := range foods {
		for _, ingredient := range current.ingredients {
			if !dangerous[ingredient] {
				part1Res++
			}
		}
	}

	// Part 2: an allergen with only one ingredient left takes it from the others
	found := map[string]string{}
	for len(found) < len(candidates) {
		for allergen, options := range candidates {
			if len(options) == 1 {
				for ingredient := range options {
					found[allergen] = ingredient
				}
				for _, other := range candidates {
					delete(other, found[allergen])
				}
			}
		}
	}

	allergens := []string{}
	for allergen := range found {
		allergens = append(allergens, allergen)
	}
	sort.Strings(allergens)
	ingredients := []string{}
	for _, allergen := range allergens {
		ingredients = append(ingredients, found[allergen])
	}
	part2Res := strings.Join(ingredients, ",")

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
