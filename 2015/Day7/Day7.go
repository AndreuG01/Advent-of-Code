package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

const MASK = 0xFFFF // signals are 16-bit

// Instructions are not in order, so first store how each wire is computed,
// then resolve wires recursively (memoized) when asked for.
var circuit = map[string][]string{}
var cache = map[string]int{}

func signal(operand string) int {
	if num, err := strconv.Atoi(operand); err == nil {
		return num
	}
	if value, found := cache[operand]; found {
		return value
	}

	operation := circuit[operand]
	res := 0
	if len(operation) == 1 {
		// e.g. "123 -> x" or "lx -> a"
		res = signal(operation[0])
	} else if len(operation) == 2 {
		// NOT x
		res = ^signal(operation[1]) & MASK
	} else {
		one, action, two := operation[0], operation[1], operation[2]
		switch action {
		case "AND":
			res = signal(one) & signal(two)
		case "OR":
			res = signal(one) | signal(two)
		case "LSHIFT":
			res = (signal(one) << signal(two)) & MASK
		case "RSHIFT":
			res = signal(one) >> signal(two)
		default:
			panic("Unknown action: " + action)
		}
	}
	cache[operand] = res
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	part1Res := 0
	part2Res := 0

	for _, line := range fileContent {
		sides := strings.Split(line, " -> ")
		circuit[sides[1]] = strings.Split(sides[0], " ")
	}

	if _, found := circuit["a"]; found {
		part1Res = signal("a")

		// Part 2: override wire b with part 1's signal, reset all wires and rerun
		circuit["b"] = []string{strconv.Itoa(part1Res)}
		cache = map[string]int{}
		part2Res = signal("a")
	} else {
		// The example has no wire "a": show every wire instead
		wires := []string{}
		for wire := range circuit {
			wires = append(wires, wire)
		}
		sort.Strings(wires)
		for _, wire := range wires {
			fmt.Printf("%s: %d\n", wire, signal(wire))
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
