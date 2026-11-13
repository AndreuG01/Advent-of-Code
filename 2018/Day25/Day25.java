import java.nio.file.*;
import java.util.*;

public class Day25 {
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

    static long distance(long[] a, long[] b) {
        long total = 0;
        for (int i = 0; i < a.length; i++) total += Math.abs(a[i] - b[i]);
        return total;
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        List<long[]> points = new ArrayList<>();
        for (String line : readLines()) points.add(numbersIn(line));

        // Flood fill: every point reached from a new one is in its constellation
        int part1Res = 0;
        boolean[] visited = new boolean[points.size()];
        for (int start = 0; start < points.size(); start++) {
            if (visited[start]) continue;
            part1Res++;
            visited[start] = true;
            ArrayDeque<Integer> pending = new ArrayDeque<>(List.of(start));
            while (!pending.isEmpty()) {
                int curr = pending.pop();
                for (int other = 0; other < points.size(); other++) {
                    if (!visited[other] && distance(points.get(curr), points.get(other)) <= 3) {
                        visited[other] = true;
                        pending.push(other);
                    }
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: 0");
    }
}
