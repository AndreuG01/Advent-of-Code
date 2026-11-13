import java.nio.file.*;
import java.util.*;

public class Day22 {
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

    static long depth, targetX, targetY;
    static Map<List<Long>, Long> erosionLevels = new HashMap<>();

    static long erosion(long x, long y) {
        List<Long> key = List.of(x, y);
        Long known = erosionLevels.get(key);
        if (known != null) return known;

        long geologic;
        if ((x == 0 && y == 0) || (x == targetX && y == targetY)) {
            geologic = 0;
        } else if (y == 0) {
            geologic = x * 16807;
        } else if (x == 0) {
            geologic = y * 48271;
        } else {
            geologic = erosion(x - 1, y) * erosion(x, y - 1);
        }
        long level = (geologic + depth) % 20183;
        erosionLevels.put(key, level);
        return level;
    }

    static long region(long x, long y) {
        return erosion(x, y) % 3;
    }

    record State(long x, long y, long tool) {}
    record Entry(long time, State state) {}

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        long[] numbers = numbersIn(readText());
        depth = numbers[0];
        targetX = numbers[1];
        targetY = numbers[2];

        // Each region type forbids the tool with its same number
        final long TORCH = 1;

        // Build the map row by row, so the recursion above stays shallow
        long part1Res = 0;
        for (long y = 0; y <= targetY; y++) {
            for (long x = 0; x <= targetX; x++) part1Res += region(x, y);
        }

        // Dijkstra over (x, y, tool)
        State start = new State(0, 0, TORCH);
        State goal = new State(targetX, targetY, TORCH);
        Map<State, Long> times = new HashMap<>();
        times.put(start, 0L);
        PriorityQueue<Entry> queue = new PriorityQueue<>(Comparator.comparingLong(Entry::time));
        queue.add(new Entry(0, start));

        long part2Res = 0;
        while (!queue.isEmpty()) {
            Entry entry = queue.poll();
            long time = entry.time();
            State state = entry.state();
            if (state.equals(goal)) {
                part2Res = time;
                break;
            }
            if (time > times.get(state)) continue;

            long x = state.x(), y = state.y(), tool = state.tool();
            List<Entry> moves = new ArrayList<>();
            // Change to the other tool allowed here
            moves.add(new Entry(time + 7, new State(x, y, 3 - region(x, y) - tool)));

            long[][] around = {{x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}};
            for (long[] next : around) {
                if (next[0] >= 0 && next[1] >= 0 && region(next[0], next[1]) != tool) {
                    moves.add(new Entry(time + 1, new State(next[0], next[1], tool)));
                }
            }

            for (Entry move : moves) {
                if (move.time() < times.getOrDefault(move.state(), Long.MAX_VALUE)) {
                    times.put(move.state(), move.time());
                    queue.add(move);
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
