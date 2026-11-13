import java.nio.file.*;
import java.util.*;

public class Day3 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Point(int x, int y) {}

    static Map<Point, Integer> wirePoints(String path) {
        // points[point] = the steps needed to reach that point for the first time
        Map<Point, Integer> points = new HashMap<>();
        int x = 0, y = 0, steps = 0;
        for (String move : path.split(",")) {
            char direction = move.charAt(0);
            int dx = direction == 'R' ? 1 : direction == 'L' ? -1 : 0;
            int dy = direction == 'U' ? 1 : direction == 'D' ? -1 : 0;
            int length = Integer.parseInt(move.substring(1));
            for (int i = 0; i < length; i++) {
                x += dx;
                y += dy;
                steps++;
                points.putIfAbsent(new Point(x, y), steps);
            }
        }
        return points;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);
        Map<Point, Integer> first = wirePoints(fileContent.get(0));
        Map<Point, Integer> second = wirePoints(fileContent.get(1));

        int part1Res = Integer.MAX_VALUE;
        int part2Res = Integer.MAX_VALUE;
        for (Point point : first.keySet()) {
            if (!second.containsKey(point)) continue;
            part1Res = Math.min(part1Res, Math.abs(point.x) + Math.abs(point.y));
            part2Res = Math.min(part2Res, first.get(point) + second.get(point));
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
