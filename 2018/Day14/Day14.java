import java.nio.file.*;
import java.util.*;

public class Day14 {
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
        String fileContent = readText();
        int numRecipes = Integer.parseInt(fileContent);
        int[] target = fileContent.chars().map(digit -> digit - '0').toArray();

        // Scores in a growing array: a list of boxed numbers would be much slower
        byte[] scores = new byte[1 << 20];
        scores[0] = 3;
        scores[1] = 7;
        int count = 2;
        int elf1 = 0;
        int elf2 = 1;
        int matched = 0;  // scores checked so far against the target
        int part2Res = 0;

        while (part2Res == 0 || count < numRecipes + 10) {
            if (count + 2 > scores.length) scores = Arrays.copyOf(scores, scores.length * 2);
            int total = scores[elf1] + scores[elf2];
            if (total >= 10) scores[count++] = (byte) (total / 10);
            scores[count++] = (byte) (total % 10);
            elf1 = (elf1 + 1 + scores[elf1]) % count;
            elf2 = (elf2 + 1 + scores[elf2]) % count;

            // A round can add two scores, so look at every new position
            while (part2Res == 0 && matched + target.length <= count) {
                boolean same = true;
                for (int i = 0; i < target.length; i++) {
                    if (scores[matched + i] != target[i]) same = false;
                }
                if (same) part2Res = matched;
                matched++;
            }
        }

        StringBuilder part1Res = new StringBuilder();
        for (int i = numRecipes; i < numRecipes + 10; i++) part1Res.append(scores[i]);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
