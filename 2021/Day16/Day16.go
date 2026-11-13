package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readLines(path string) []string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.Split(strings.TrimRight(string(data), "\n"), "\n")
}

const groupLength = 5

var bits string
var position = 0
var versionSum = 0

func readBits(amount int) int {
	value, _ := strconv.ParseInt(bits[position:position+amount], 2, 64)
	position += amount
	return int(value)
}

func readLiteral() int {
	value := 0
	lastGroup := false
	for !lastGroup {
		lastGroup = readBits(1) == 0
		value = value*16 + readBits(groupLength-1)
	}
	return value
}

func boolValue(condition bool) int {
	if condition {
		return 1
	}
	return 0
}

func applyOperation(packetId int, values []int) int {
	switch packetId {
	case 0:
		total := 0
		for _, value := range values {
			total += value
		}
		return total
	case 1:
		total := 1
		for _, value := range values {
			total *= value
		}
		return total
	case 2:
		lowest := values[0]
		for _, value := range values {
			lowest = min(lowest, value)
		}
		return lowest
	case 3:
		highest := values[0]
		for _, value := range values {
			highest = max(highest, value)
		}
		return highest
	case 5:
		return boolValue(values[0] > values[1])
	case 6:
		return boolValue(values[0] < values[1])
	}
	return boolValue(values[0] == values[1])
}

func readPacket() int {
	// Reads the packet at position, adding its version to versionSum, and returns its value
	versionSum += readBits(3)
	packetId := readBits(3)
	if packetId == 4 {
		return readLiteral()
	}

	values := []int{}
	if readBits(1) == 0 {
		end := readBits(15)
		end += position
		for position < end {
			values = append(values, readPacket())
		}
	} else {
		amount := readBits(11)
		for i := 0; i < amount; i++ {
			values = append(values, readPacket())
		}
	}
	return applyOperation(packetId, values)
}

func main() {
	fileContent := readLines(os.Args[1])

	var builder strings.Builder
	for _, char := range fileContent[0] {
		value, _ := strconv.ParseInt(string(char), 16, 64)
		fmt.Fprintf(&builder, "%04b", value)
	}
	bits = builder.String()

	part2Res := readPacket()
	part1Res := versionSum

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
