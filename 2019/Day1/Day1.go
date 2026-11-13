package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readInput(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

func fuelFor(mass int) int {
	return mass/3 - 2
}

func totalFuel(mass int) int {
	// The fuel also has mass, so keep adding fuel until it needs none
	total := 0
	fuel := fuelFor(mass)
	for fuel > 0 {
		total += fuel
		fuel = fuelFor(fuel)
	}
	return total
}

func main() {
	fileContent := readInput(os.Args[1])

	part1Res := 0
	part2Res := 0

	for _, line := range strings.Split(fileContent, "\n") {
		mass, _ := strconv.Atoi(line)
		part1Res += fuelFor(mass)
		part2Res += totalFuel(mass)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
