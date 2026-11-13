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

var components [][2]int
var used []bool
var part1Res, part2Res, longest int

func build(port int, length int, strength int) {
	part1Res = max(part1Res, strength)
	if length > longest || (length == longest && strength > part2Res) {
		longest = length
		part2Res = strength
	}

	for i, component := range components {
		a, b := component[0], component[1]
		if used[i] || (port != a && port != b) {
			continue
		}
		used[i] = true
		next := a
		if port == a {
			next = b
		}
		build(next, length+1, strength+a+b)
		used[i] = false
	}
}

func main() {
	for _, line := range strings.Split(readInput(), "\n") {
		ports := strings.Split(line, "/")
		a, _ := strconv.Atoi(ports[0])
		b, _ := strconv.Atoi(ports[1])
		components = append(components, [2]int{a, b})
	}
	used = make([]bool, len(components))

	build(0, 0, 0)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
