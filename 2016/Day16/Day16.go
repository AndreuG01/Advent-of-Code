package main

import (
	"fmt"
	"os"
	"strings"
)

func dragon(start string, length int) []byte {
	data := []byte(start)
	for len(data) < length {
		size := len(data)
		data = append(data, '0')
		for i := size - 1; i >= 0; i-- {
			data = append(data, '0'+'1'-data[i])
		}
	}
	return data[:length]
}

func checksum(data []byte) string {
	// Each round halves the length until it's odd, so a checksum character comes
	// from a chunk of size 2^rounds: it's 1 when the chunk has an even number of 1s
	chunk := 1
	for (len(data)/chunk)%2 == 0 {
		chunk *= 2
	}

	res := []byte{}
	for start := 0; start < len(data); start += chunk {
		ones := 0
		for _, bit := range data[start : start+chunk] {
			if bit == '1' {
				ones++
			}
		}
		if ones%2 == 0 {
			res = append(res, '1')
		} else {
			res = append(res, '0')
		}
	}
	return string(res)
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	// The example fills a smaller disk
	length := 272
	if strings.Contains(os.Args[1], "example") {
		length = 20
	}
	part1Res := checksum(dragon(fileContent, length))
	part2Res := checksum(dragon(fileContent, 35651584))

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
