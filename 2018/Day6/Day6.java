import java.nio.file.*;
import java.util.*;

public class Day6 {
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
        List<long[]> coordinates = new ArrayList<>();
        for (String line : readLines()) coordinates.add(numbersIn(line));

        // The example uses a smaller limit than the real input
        int maxTotal = inputPath.contains("example") ? 32 : 10000;

        long minX = Long.MAX_VALUE, maxX = Long.MIN_VALUE, minY = Long.MAX_VALUE, maxY = Long.MIN_VALUE;
        for (long[] c : coordinates) {
            minX = Math.min(minX, c[0]);
            maxX = Math.max(maxX, c[0]);
            minY = Math.min(minY, c[1]);
            maxY = Math.max(maxY, c[1]);
        }

        int part2Res = 0;
        int[] areas = new int[coordinates.size()];
        Set<Integer> infinite = new HashSet<>();
        for (long x = minX; x <= maxX; x++) {
            for (long y = minY; y <= maxY; y++) {
                long closest = Long.MAX_VALUE;
                long total = 0;
                int owner = -1;
                int ties = 0;
                for (int i = 0; i < coordinates.size(); i++) {
                    long[] c = coordinates.get(i);
                    long distance = Math.abs(x - c[0]) + Math.abs(y - c[1]);
                    total += distance;
                    if (distance < closest) {
                        closest = distance;
                        owner = i;
                        ties = 1;
                    } else if (distance == closest) {
                        ties++;
                    }
                }

                if (total < maxTotal) part2Res++;

                if (ties == 1) {
                    areas[owner]++;
                    // An area that reaches the border keeps growing outside of it
                    if (x == minX || x == maxX || y == minY || y == maxY) infinite.add(owner);
                }
            }
        }

        int part1Res = 0;
        for (int i = 0; i < areas.length; i++) {
            if (!infinite.contains(i)) part1Res = Math.max(part1Res, areas[i]);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
