import java.nio.file.*;
import java.util.*;

public class Day3 {
    static String inputPath;

    static String readText() throws Exception {
        return Files.readString(Path.of(inputPath)).stripTrailing();
    }

    static List<String> readLines() throws Exception {
        return readText().lines().toList();
    }

    // Every integer in a line, with its sign when it has one
    static long[] numbersIn(String line) {
        List<Long> numbers = new ArrayList<>();
        int i = 0;
        while (i < line.length()) {
            boolean negative = line.charAt(i) == '-' && i + 1 < line.length() && Character.isDigit(line.charAt(i + 1));
            if (Character.isDigit(line.charAt(i)) || negative) {
                int end = i + (negative ? 1 : 0);
                long value = 0;
                while (end < line.length() && Character.isDigit(line.charAt(end))) {
                    value = value * 10 + line.charAt(end) - '0';
                    end++;
                }
                numbers.add(negative ? -value : value);
                i = end;
            } else {
                i++;
            }
        }
        return numbers.stream().mapToLong(Long::longValue).toArray();
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        // e.g. "#123 @ 3,2: 5x4" -> (123, 3, 2, 5, 4)
        List<long[]> claims = new ArrayList<>();
        for (String line : readLines()) claims.add(numbersIn(line));

        Map<Long, Integer> fabric = new HashMap<>();
        for (long[] claim : claims) {
            for (long x = claim[1]; x < claim[1] + claim[3]; x++) {
                for (long y = claim[2]; y < claim[2] + claim[4]; y++) fabric.merge(x * 100000 + y, 1, Integer::sum);
            }
        }

        int part1Res = 0;
        for (int count : fabric.values()) {
            if (count >= 2) part1Res++;
        }

        long part2Res = 0;
        for (long[] claim : claims) {
            boolean intact = true;
            for (long x = claim[1]; x < claim[1] + claim[3]; x++) {
                for (long y = claim[2]; y < claim[2] + claim[4]; y++) {
                    if (fabric.get(x * 100000 + y) != 1) intact = false;
                }
            }
            if (intact) part2Res = claim[0];
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
