import java.nio.file.*;
import java.util.*;

public class Day1 {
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
        List<String> lines = readLines();
        long[] changes = new long[lines.size()];
        for (int i = 0; i < changes.length; i++) changes[i] = numbersIn(lines.get(i))[0];

        long part1Res = 0;
        for (long change : changes) part1Res += change;

        // Keep going through the list until a frequency appears for the second time
        long part2Res = 0;
        long frequency = 0;
        Set<Long> seen = new HashSet<>(List.of(0L));
        boolean found = false;
        while (!found) {
            for (long change : changes) {
                frequency += change;
                if (!seen.add(frequency)) {
                    part2Res = frequency;
                    found = true;
                    break;
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
