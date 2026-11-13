package main

import (
	"fmt"
	"os"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")
	digits := []string{"one", "two", "three", "four", "five", "six", "seven", "eight", "nine"}

	part1Res := 0
	part2Res := 0

	for _, line := range fileContent {
		nums1 := []int{}
		nums2 := []int{}
		for pos := 0; pos < len(line); pos++ {
			if line[pos] >= '0' && line[pos] <= '9' {
				nums1 = append(nums1, int(line[pos]-'0'))
				nums2 = append(nums2, int(line[pos]-'0'))
			}
			for digit, val := range digits {
				if strings.HasPrefix(line[pos:], val) {
					nums2 = append(nums2, digit+1)
				}
			}
		}
		if len(nums1) > 0 {
			part1Res += nums1[0]*10 + nums1[len(nums1)-1]
		}
		if len(nums2) > 0 {
			part2Res += nums2[0]*10 + nums2[len(nums2)-1]
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
