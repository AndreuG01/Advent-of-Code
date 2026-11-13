import java.nio.file.*;
import java.util.*;

public class Day25 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static String lastWord(String line) {
        String[] words = line.replaceAll("[.:]$", "").trim().split(" ");
        return words[words.length - 1];
    }

    static int stateIndex(String name) {
        return name.charAt(0) - 'A';
    }

    public static void main(String[] args) throws Exception {
        List<String> lines = readLines(args[0]);
        int state = stateIndex(lastWord(lines.get(0)));
        int steps = Integer.parseInt(lines.get(1).split(" ")[5]);

        // rules[state][value] = {value to write, cursor movement, next state}
        List<int[][]> rules = new ArrayList<>();
        for (int start = 3; start < lines.size(); start += 10) {
            int[][] rule = new int[2][];
            for (int value = 0; value < 2; value++) {
                int first = start + 2 + value * 4;
                rule[value] = new int[] {
                    Integer.parseInt(lastWord(lines.get(first))),
                    lastWord(lines.get(first + 1)).equals("right") ? 1 : -1,
                    stateIndex(lastWord(lines.get(first + 2))),
                };
            }
            rules.add(rule);
        }

        // The tape as an array that grows in both directions from its middle
        int[] tape = new int[2 * steps + 3];
        int cursor = steps + 1;
        for (int step = 0; step < steps; step++) {
            int[] rule = rules.get(state)[tape[cursor]];
            tape[cursor] = rule[0];
            cursor += rule[1];
            state = rule[2];
        }

        int part1Res = Arrays.stream(tape).sum();
        int part2Res = 0;

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
