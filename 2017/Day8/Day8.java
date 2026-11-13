import java.nio.file.*;
import java.util.*;

public class Day8 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static boolean holds(int a, String comparison, int b) {
        return switch (comparison) {
            case ">" -> a > b;
            case "<" -> a < b;
            case ">=" -> a >= b;
            case "<=" -> a <= b;
            case "==" -> a == b;
            default -> a != b;
        };
    }

    public static void main(String[] args) throws Exception {
        int part2Res = 0;

        Map<String, Integer> registers = new HashMap<>();
        for (String line : readLines(args[0])) {
            // e.g. "c inc -20 if c == 10"
            String[] words = line.split(" ");
            int amount = Integer.parseInt(words[2]);
            registers.putIfAbsent(words[0], 0);
            if (holds(registers.getOrDefault(words[4], 0), words[5], Integer.parseInt(words[6]))) {
                registers.merge(words[0], words[1].equals("inc") ? amount : -amount, Integer::sum);
                part2Res = Math.max(part2Res, registers.get(words[0]));
            }
        }

        int part1Res = Collections.max(registers.values());

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
