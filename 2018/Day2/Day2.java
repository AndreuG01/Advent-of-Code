import java.nio.file.*;
import java.util.*;

public class Day2 {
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

    static String commonLetters(String a, String b) {
        StringBuilder common = new StringBuilder();
        for (int i = 0; i < a.length(); i++) {
            if (a.charAt(i) == b.charAt(i)) common.append(a.charAt(i));
        }
        return common.toString();
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        List<String> boxIds = readLines();

        int twos = 0;
        int threes = 0;
        for (String boxId : boxIds) {
            Map<Character, Integer> counts = new HashMap<>();
            for (char c : boxId.toCharArray()) counts.merge(c, 1, Integer::sum);
            if (counts.containsValue(2)) twos++;
            if (counts.containsValue(3)) threes++;
        }
        int part1Res = twos * threes;

        // Two ids that differ in exactly one position
        String part2Res = "";
        for (int i = 0; i < boxIds.size(); i++) {
            for (int j = i + 1; j < boxIds.size(); j++) {
                String common = commonLetters(boxIds.get(i), boxIds.get(j));
                if (common.length() == boxIds.get(i).length() - 1 && part2Res.isEmpty()) part2Res = common;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
