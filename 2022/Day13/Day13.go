package main

import (
	"encoding/json"
	"fmt"
	"os"
	"strings"
)

// compare is negative if a goes first, positive if b goes first, 0 if they are the same
func compare(a, b any) int {
	numA, aIsNumber := a.(float64)
	numB, bIsNumber := b.(float64)
	if aIsNumber && bIsNumber {
		return int(numA - numB)
	}
	if aIsNumber {
		return compare([]any{a}, b)
	}
	if bIsNumber {
		return compare(a, []any{b})
	}
	listA := a.([]any)
	listB := b.([]any)
	for i := 0; i < len(listA) && i < len(listB); i++ {
		res := compare(listA[i], listB[i])
		if res != 0 {
			return res
		}
	}
	return len(listA) - len(listB)
}

func parse(text string) any {
	var packet any
	json.Unmarshal([]byte(text), &packet)
	return packet
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	packets := []any{}
	for _, line := range strings.Fields(string(data)) {
		packets = append(packets, parse(line))
	}

	part1Res := 0
	for i := 0; i+1 < len(packets); i += 2 {
		if compare(packets[i], packets[i+1]) < 0 {
			part1Res += i/2 + 1
		}
	}

	// No need to sort: a divider's position is how many packets go before it
	position1 := 1
	position2 := 2
	for _, packet := range packets {
		if compare(packet, parse("[[2]]")) < 0 {
			position1++
		}
		if compare(packet, parse("[[6]]")) < 0 {
			position2++
		}
	}
	part2Res := position1 * position2

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
