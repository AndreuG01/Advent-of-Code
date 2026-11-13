import java.nio.file.*;
import java.util.*;

public class Day21 {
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

    static long seed, multiplier;

    static long nextValue(long start) {
        long bits = start | 65536;
        long value = seed;
        while (true) {
            value = (((value + (bits & 255)) & 16777215) * multiplier) & 16777215;
            if (bits < 256) return value;
            bits /= 256;
        }
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        List<String> lines = readLines();

        // The program only stops when a generated number equals register 0, so the
        // program is this same loop written directly, reading its two constants from
        // the input (the first line is the #ip one)
        seed = numbersIn(lines.get(8))[0];
        multiplier = numbersIn(lines.get(12))[1];

        // Part 1: the first number generated stops the program soonest.
        // Part 2: the numbers end up repeating, so the last new one takes the longest
        Set<Long> seen = new HashSet<>();
        long value = nextValue(0);
        long part1Res = value;
        long part2Res = 0;
        while (seen.add(value)) {
            part2Res = value;
            value = nextValue(value);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
