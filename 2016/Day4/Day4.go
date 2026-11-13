package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

func checksum(name string) string {
	counts := map[byte]int{}
	letters := []byte{}
	for i := 0; i < len(name); i++ {
		if name[i] == '-' {
			continue
		}
		if counts[name[i]] == 0 {
			letters = append(letters, name[i])
		}
		counts[name[i]]++
	}
	// Most common letters first, ties in alphabetical order
	sort.Slice(letters, func(i, j int) bool {
		if counts[letters[i]] != counts[letters[j]] {
			return counts[letters[i]] > counts[letters[j]]
		}
		return letters[i] < letters[j]
	})
	if len(letters) > 5 {
		letters = letters[:5]
	}
	return string(letters)
}

func decrypt(name string, sector int) string {
	res := []byte{}
	for i := 0; i < len(name); i++ {
		if name[i] == '-' {
			res = append(res, ' ')
		} else {
			res = append(res, byte((int(name[i]-'a')+sector)%26)+'a')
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

	part1Res := 0
	part2Res := 0

	for _, line := range strings.Split(fileContent, "\n") {
		// e.g. "aaaaa-bbb-z-y-x-123[abxyz]"
		dash := strings.LastIndex(line, "-")
		name, rest := line[:dash], line[dash+1:]
		fields := strings.Split(strings.TrimRight(rest, "]"), "[")
		sector, _ := strconv.Atoi(fields[0])
		expected := fields[1]

		if checksum(name) == expected {
			part1Res += sector
			if strings.Contains(decrypt(name, sector), "northpole") {
				part2Res = sector
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
