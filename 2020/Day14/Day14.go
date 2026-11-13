package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

// Reads the mask as a binary number, with its X replaced
func maskValue(mask string, replacement string) uint64 {
	res, _ := strconv.ParseUint(strings.ReplaceAll(mask, "X", replacement), 2, 64)
	return res
}

func floatingAddresses(address uint64, mask string) []uint64 {
	// The 1s of the mask set bits and each X doubles the addresses
	addresses := []uint64{address | maskValue(mask, "0")}
	for i, char := range mask {
		if char == 'X' {
			bit := uint64(1) << (len(mask) - 1 - i)
			for j := range addresses {
				addresses[j] &^= bit
			}
			for _, val := range addresses[:len(addresses):len(addresses)] {
				addresses = append(addresses, val|bit)
			}
		}
	}
	return addresses
}

func total(memory map[uint64]uint64) uint64 {
	res := uint64(0)
	for _, value := range memory {
		res += value
	}
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))
	lines := strings.Split(fileContent, "\n")

	memory := map[uint64]uint64{}
	mask := ""
	for _, line := range lines {
		left, right, _ := strings.Cut(line, " = ")
		if left == "mask" {
			mask = right
		} else {
			address, _ := strconv.ParseUint(left[4:len(left)-1], 10, 64)
			value, _ := strconv.ParseUint(right, 10, 64)
			// The 1s of the mask set bits, the 0s clear them
			memory[address] = (value | maskValue(mask, "0")) & maskValue(mask, "1")
		}
	}
	part1Res := total(memory)

	// Part 2: the mask now changes where the values go
	memory = map[uint64]uint64{}
	for _, line := range lines {
		left, right, _ := strings.Cut(line, " = ")
		if left == "mask" {
			mask = right
		} else {
			address, _ := strconv.ParseUint(left[4:len(left)-1], 10, 64)
			value, _ := strconv.ParseUint(right, 10, 64)
			for _, floating := range floatingAddresses(address, mask) {
				memory[floating] = value
			}
		}
	}
	part2Res := total(memory)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
