package main

import (
	"fmt"
	"os"
	"slices"
	"strconv"
	"strings"
)

var required = []string{"byr", "iyr", "eyr", "hgt", "hcl", "ecl", "pid"}

func isDigits(value string) bool {
	if value == "" {
		return false
	}
	for _, char := range value {
		if char < '0' || char > '9' {
			return false
		}
	}
	return true
}

func validYear(value string, low int, high int) bool {
	if len(value) != 4 || !isDigits(value) {
		return false
	}
	year, _ := strconv.Atoi(value)
	return low <= year && year <= high
}

func validHeight(value string) bool {
	if len(value) < 2 {
		return false
	}
	number, unit := value[:len(value)-2], value[len(value)-2:]
	if !isDigits(number) {
		return false
	}
	height, _ := strconv.Atoi(number)
	if unit == "cm" {
		return 150 <= height && height <= 193
	}
	if unit == "in" {
		return 59 <= height && height <= 76
	}
	return false
}

func validHair(hair string) bool {
	if len(hair) != 7 || hair[0] != '#' {
		return false
	}
	for _, char := range hair[1:] {
		if !strings.ContainsRune("0123456789abcdef", char) {
			return false
		}
	}
	return true
}

func validValues(passport map[string]string) bool {
	eyes := []string{"amb", "blu", "brn", "gry", "grn", "hzl", "oth"}
	return validYear(passport["byr"], 1920, 2002) &&
		validYear(passport["iyr"], 2010, 2020) &&
		validYear(passport["eyr"], 2020, 2030) &&
		validHeight(passport["hgt"]) &&
		validHair(passport["hcl"]) &&
		slices.Contains(eyes, passport["ecl"]) &&
		len(passport["pid"]) == 9 && isDigits(passport["pid"])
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

	for _, block := range strings.Split(fileContent, "\n\n") {
		passport := map[string]string{}
		for _, field := range strings.Fields(block) {
			key, value, _ := strings.Cut(field, ":")
			passport[key] = value
		}

		complete := true
		for _, key := range required {
			if _, ok := passport[key]; !ok {
				complete = false
			}
		}
		if complete {
			part1Res++
			if validValues(passport) {
				part2Res++
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
