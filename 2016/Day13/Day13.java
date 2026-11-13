import java.nio.file.*;
import java.util.*;

public class Day13 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Point(int x, int y) {}

    static int favourite;

    static boolean isOpen(int x, int y) {
        int number = x * x + 3 * x + 2 * x * y + y + y * y + favourite;
        return Integer.bitCount(number) % 2 == 0;
    }

    public static void main(String[] args) throws Exception {
        favourite = Integer.parseInt(readText(args[0]));

        int part1Res = 0;
        int part2Res = 0;

        // The example walks to another place
        Point target = args[0].contains("example") ? new Point(7, 4) : new Point(31, 39);

        Map<Point, Integer> steps = new HashMap<>();
        steps.put(new Point(1, 1), 0);
        Deque<Point> queue = new ArrayDeque<>();
        queue.add(new Point(1, 1));
        while (!queue.isEmpty()) {
            Point place = queue.poll();
            int distance = steps.get(place);
            if (place.equals(target)) part1Res = distance;
            // Stop once the target is found and every place within 50 steps is seen
            if (part1Res != 0 && distance > 50) break;
            int[][] neighbours = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
            for (int[] move : neighbours) {
                Point next = new Point(place.x() + move[0], place.y() + move[1]);
                if (next.x() >= 0 && next.y() >= 0 && !steps.containsKey(next) && isOpen(next.x(), next.y())) {
                    steps.put(next, distance + 1);
                    queue.add(next);
                }
            }
        }

        for (int distance : steps.values()) {
            if (distance <= 50) part2Res += 1;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
