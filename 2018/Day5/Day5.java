import java.nio.file.*;
import java.util.*;

public class Day5 {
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

    static int react(String polymer) {
        // Same letter, opposite case: their codes differ by exactly 32
        char[] stack = new char[polymer.length()];
        int size = 0;
        for (char unit : polymer.toCharArray()) {
            if (size > 0 && Math.abs(stack[size - 1] - unit) == 32) {
                size--;
            } else {
                stack[size++] = unit;
            }
        }
        return size;
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        String fileContent = readText();

        int part1Res = react(fileContent);

        int part2Res = fileContent.length();
        for (char letter = 'a'; letter <= 'z'; letter++) {
            String without = fileContent.replace(String.valueOf(letter), "").replace(String.valueOf(Character.toUpperCase(letter)), "");
            part2Res = Math.min(part2Res, react(without));
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
