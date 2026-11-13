package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readInput() string {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

func dance(moves []string, programs []byte) []byte {
	for _, move := range moves {
		if move[0] == 's' {
			spin, _ := strconv.Atoi(move[1:])
			if spin < len(programs) {
				cut := len(programs) - spin
				programs = append(append([]byte{}, programs[cut:]...), programs[:cut]...)
			}
		} else if move[0] == 'x' {
			positions := strings.Split(move[1:], "/")
			a, _ := strconv.Atoi(positions[0])
			b, _ := strconv.Atoi(positions[1])
			programs[a], programs[b] = programs[b], programs[a]
		} else {
			a := strings.IndexByte(string(programs), move[1])
			b := strings.IndexByte(string(programs), move[3])
			programs[a], programs[b] = programs[b], programs[a]
		}
	}
	return programs
}

func main() {
	moves := strings.Split(readInput(), ",")

	// The example dances with five programs instead of sixteen
	size := 16
	if strings.Contains(os.Args[1], "example") {
		size = 5
	}

	start := []byte{}
	for i := 0; i < size; i++ {
		start = append(start, byte('a'+i))
	}
	part1Res := string(dance(moves, append([]byte{}, start...)))

	// The dance repeats after a few rounds, so a billion dances need only the remainder
	orders := []string{}
	seen := map[string]bool{}
	programs := append([]byte{}, start...)
	for !seen[string(programs)] {
		seen[string(programs)] = true
		orders = append(orders, string(programs))
		programs = dance(moves, programs)
	}
	part2Res := orders[1_000_000_000%len(orders)]

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
