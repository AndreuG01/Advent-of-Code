import java.nio.file.*;
import java.util.*;

public class Day21 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    // {row, col} of every button; ' ' marks the gap the arms must never point at
    static Map<Character, int[]> numericKeypad = new HashMap<>();
    static Map<Character, int[]> directionalKeypad = new HashMap<>();

    static void addRow(Map<Character, int[]> keypad, int row, String buttons) {
        for (int col = 0; col < buttons.length(); col++) keypad.put(buttons.charAt(col), new int[] {row, col});
    }

    static List<String> candidateMoves(Map<Character, int[]> keypad, char start, char end) {
        // Changing direction as few times as possible is always best, so only try
        // all horizontal moves then all vertical ones, or the other way round,
        // skipping whichever order would sweep the arm over the gap
        int r1 = keypad.get(start)[0], c1 = keypad.get(start)[1];
        int r2 = keypad.get(end)[0], c2 = keypad.get(end)[1];
        String horizontal = (c2 > c1 ? ">" : "<").repeat(Math.abs(c2 - c1));
        String vertical = (r2 > r1 ? "v" : "^").repeat(Math.abs(r2 - r1));
        int[] gap = keypad.get(' ');

        List<String> moves = new ArrayList<>();
        if (r1 != gap[0] || c2 != gap[1]) moves.add(horizontal + vertical + "A");
        if (r2 != gap[0] || c1 != gap[1]) moves.add(vertical + horizontal + "A");
        return moves;
    }

    static Map<String, Long> cache = new HashMap<>();

    // Fewest presses on my own keypad needed for the robot `robots` levels away to
    // type `sequence`. Every arm starts on A and goes back to A after each press it
    // makes, so each move can be solved independently.
    static long presses(String sequence, int robots, boolean numeric) {
        if (robots == 0) return sequence.length();
        String key = sequence + "," + robots + "," + numeric;
        Long known = cache.get(key);
        if (known != null) return known;

        Map<Character, int[]> keypad = numeric ? numericKeypad : directionalKeypad;
        long total = 0;
        char start = 'A';
        for (char end : sequence.toCharArray()) {
            long best = Long.MAX_VALUE;
            for (String moves : candidateMoves(keypad, start, end)) best = Math.min(best, presses(moves, robots - 1, false));
            total += best;
            start = end;
        }
        cache.put(key, total);
        return total;
    }

    static long totalComplexity(List<String> codes, int robots) {
        long total = 0;
        for (String code : codes) {
            total += presses(code, robots, true) * Long.parseLong(code.substring(0, code.length() - 1));
        }
        return total;
    }

    public static void main(String[] args) throws Exception {
        List<String> codes = readLines(args[0]);

        addRow(numericKeypad, 0, "789");
        addRow(numericKeypad, 1, "456");
        addRow(numericKeypad, 2, "123");
        addRow(numericKeypad, 3, " 0A");
        addRow(directionalKeypad, 0, " ^A");
        addRow(directionalKeypad, 1, "<v>");

        // The robot at the door plus the two robots on directional keypads
        System.out.println("Part 1 res: " + totalComplexity(codes, 3));
        // Part 2: the robot at the door plus 25 robots on directional keypads
        System.out.println("Part 2 res: " + totalComplexity(codes, 26));
    }
}
