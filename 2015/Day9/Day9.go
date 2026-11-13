package main

import (
	"fmt"
	"math"
	"os"
	"strconv"
	"strings"
)

var distances = map[[2]string]int{}
var shortest = math.MaxInt
var longest = 0

// Few cities (8! = 40320 orders), so trying every order is fast enough
func tryRoutes(route []string, start int) {
	if start == len(route) {
		length := 0
		for i := 0; i+1 < len(route); i++ {
			length += distances[[2]string{route[i], route[i+1]}]
		}
		shortest = min(shortest, length)
		longest = max(longest, length)
		return
	}
	for i := start; i < len(route); i++ {
		route[start], route[i] = route[i], route[start]
		tryRoutes(route, start+1)
		route[start], route[i] = route[i], route[start]
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	// Distances work both ways, so store each pair in both directions
	seen := map[string]bool{}
	cities := []string{}
	for _, line := range fileContent {
		sides := strings.Split(line, " = ")
		ends := strings.Split(sides[0], " to ")
		dist, _ := strconv.Atoi(sides[1])
		distances[[2]string{ends[0], ends[1]}] = dist
		distances[[2]string{ends[1], ends[0]}] = dist
		for _, city := range ends {
			if !seen[city] {
				seen[city] = true
				cities = append(cities, city)
			}
		}
	}

	tryRoutes(cities, 0)

	fmt.Printf("Part 1 res: %d\n", shortest)
	fmt.Printf("Part 2 res: %d\n", longest)
}
