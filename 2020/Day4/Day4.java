import java.nio.file.*;
import java.util.*;

public class Day4 {
    static final List<String> REQUIRED = List.of("byr", "iyr", "eyr", "hgt", "hcl", "ecl", "pid");
    static final List<String> EYE_COLOURS = List.of("amb", "blu", "brn", "gry", "grn", "hzl", "oth");

    static boolean validYear(String value, int low, int high) {
        if (!value.matches("[0-9]{4}")) return false;
        int year = Integer.parseInt(value);
        return low <= year && year <= high;
    }

    static boolean validHeight(String value) {
        if (!value.matches("[0-9]+(cm|in)")) return false;
        int height = Integer.parseInt(value.substring(0, value.length() - 2));
        if (value.endsWith("cm")) return 150 <= height && height <= 193;
        return 59 <= height && height <= 76;
    }

    static boolean validValues(Map<String, String> passport) {
        return validYear(passport.get("byr"), 1920, 2002)
            && validYear(passport.get("iyr"), 2010, 2020)
            && validYear(passport.get("eyr"), 2020, 2030)
            && validHeight(passport.get("hgt"))
            && passport.get("hcl").matches("#[0-9a-f]{6}")
            && EYE_COLOURS.contains(passport.get("ecl"))
            && passport.get("pid").matches("[0-9]{9}");
    }

    public static void main(String[] args) throws Exception {
        int part1Res = 0;
        int part2Res = 0;

        for (String block : Files.readString(Path.of(args[0])).strip().split("\n\n")) {
            Map<String, String> passport = new HashMap<>();
            for (String field : block.split("\\s+")) {
                String[] parts = field.split(":");
                passport.put(parts[0], parts[1]);
            }
            if (passport.keySet().containsAll(REQUIRED)) {
                part1Res++;
                if (validValues(passport)) part2Res++;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
