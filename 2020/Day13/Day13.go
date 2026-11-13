package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type bus struct {
	position int
	id       int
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

	lines := strings.Split(fileContent, "\n")
	earliest, _ := strconv.Atoi(lines[0])
	// Ignoring the buses out of service
	buses := []bus{}
	for i, text := range strings.Split(lines[1], ",") {
		if text != "x" {
			id, _ := strconv.Atoi(text)
			buses = append(buses, bus{i, id})
		}
	}

	bestWait := -1
	for _, line := range buses {
		wait := (line.id - earliest%line.id) % line.id
		if bestWait == -1 || wait < bestWait {
			bestWait = wait
			part1Res = line.id * wait
		}
	}

	// Part 2: once a timestamp works for some buses, it works again every lcm of them
	// (the IDs are prime, so their product), so each new bus is found jumping by that step
	step := 1
	for _, line := range buses {
		for (part2Res+line.position)%line.id != 0 {
			part2Res += step
		}
		step *= line.id
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
