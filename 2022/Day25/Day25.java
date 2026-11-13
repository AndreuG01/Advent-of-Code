import java.nio.file.*;
import java.util.*;

public class Day25 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static long snafuToDecimal(String snafu) {
        long number = 0;
        for (char c : snafu.toCharArray()) {
            int digit = c == '=' ? -2 : c == '-' ? -1 : c - '0';
            number = number * 5 + digit;
        }
        return number;
    }

    static String decimalToSnafu(long number) {
        String snafu = "";
        while (number > 0) {
            // The digits go from -2 to 2, so shift by 2 to use a normal base 5 digit
            int digit = (int) ((number + 2) % 5);
            snafu = "=-012".charAt(digit) + snafu;
            number = (number + 2) / 5;
        }
        return snafu;
    }

    public static void main(String[] args) throws Exception {
        long total = 0;
        for (String line : readLines(args[0])) total += snafuToDecimal(line);

        String part1Res = decimalToSnafu(total);
        int part2Res = 0;  // Day 25 has no puzzle for part 2

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
