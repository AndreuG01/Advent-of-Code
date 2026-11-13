import java.nio.file.*;
import java.util.*;

public class Day17 {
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

    // '#' clay, '|' water passing through, '~' water at rest
    static Map<Long, Character> ground = new HashMap<>();

    static long key(long x, long y) {
        return x * 1000000 + y;
    }

    static char at(long x, long y) {
        return ground.getOrDefault(key(x, y), ' ');
    }

    static boolean solid(long x, long y) {
        return at(x, y) == '#' || at(x, y) == '~';
    }

    // Walk sideways on top of something solid.
    // Returns the last x reached, and 1 if a wall stopped the water
    static long[] spread(long x, long y, long step) {
        while (true) {
            if (at(x + step, y) == '#') return new long[] {x, 1};
            x += step;
            if (!solid(x, y + 1)) return new long[] {x, 0};
        }
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        long minY = Long.MAX_VALUE, maxY = Long.MIN_VALUE;
        for (String line : readLines()) {
            long[] numbers = numbersIn(line);
            for (long other = numbers[1]; other <= numbers[2]; other++) {
                long x = line.charAt(0) == 'x' ? numbers[0] : other;
                long y = line.charAt(0) == 'x' ? other : numbers[0];
                ground.put(key(x, y), '#');
                minY = Math.min(minY, y);
                maxY = Math.max(maxY, y);
            }
        }

        ArrayDeque<long[]> sources = new ArrayDeque<>();
        sources.push(new long[] {500, 0});
        while (!sources.isEmpty()) {
            long[] source = sources.pop();
            long x = source[0], y = source[1];

            // Fall until landing on something, or leaving the map
            while (y < maxY && !solid(x, y + 1) && at(x, y + 1) != '|') {
                y++;
                ground.put(key(x, y), '|');
            }
            if (y >= maxY || at(x, y + 1) == '|') continue;

            // Fill row by row until the water finds a way out
            while (true) {
                long[] left = spread(x, y, -1);
                long[] right = spread(x, y, 1);
                boolean closed = left[1] == 1 && right[1] == 1;
                for (long column = left[0]; column <= right[0]; column++) ground.put(key(column, y), closed ? '~' : '|');
                if (!closed) {
                    if (left[1] == 0) sources.push(new long[] {left[0], y});
                    if (right[1] == 0) sources.push(new long[] {right[0], y});
                    break;
                }
                y--;
            }
        }

        int part1Res = 0, part2Res = 0;
        for (var entry : ground.entrySet()) {
            long y = entry.getKey() % 1000000;
            char cell = entry.getValue();
            if (minY <= y && y <= maxY) {
                if (cell == '|' || cell == '~') part1Res++;
                if (cell == '~') part2Res++;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
