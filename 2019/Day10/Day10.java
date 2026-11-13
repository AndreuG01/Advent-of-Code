import java.nio.file.*;
import java.util.*;

public class Day10 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Point(int x, int y) {}
    record Shot(int turn, double angle, Point asteroid) {}

    static List<Point> asteroids = new ArrayList<>();

    static int gcd(int a, int b) {
        return b == 0 ? Math.abs(a) : gcd(b, a % b);
    }

    static Map<Point, List<Point>> byDirection(Point station) {
        // Asteroids in the same direction hide each other: only the closest is visible
        Map<Point, List<Point>> directions = new HashMap<>();
        for (Point asteroid : asteroids) {
            if (asteroid.equals(station)) continue;
            int dx = asteroid.x - station.x;
            int dy = asteroid.y - station.y;
            int divisor = gcd(dx, dy);
            directions.computeIfAbsent(new Point(dx / divisor, dy / divisor), key -> new ArrayList<>()).add(asteroid);
        }
        return directions;
    }

    static double clockwiseAngle(Point direction) {
        // 0 is straight up, and y grows downwards
        double angle = Math.atan2(direction.x, -direction.y);
        return angle >= 0 ? angle : angle + 2 * Math.PI;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);
        for (int y = 0; y < fileContent.size(); y++) {
            for (int x = 0; x < fileContent.get(y).length(); x++) {
                if (fileContent.get(y).charAt(x) == '#') asteroids.add(new Point(x, y));
            }
        }

        Point best = asteroids.get(0);
        int part1Res = 0;
        for (Point asteroid : asteroids) {
            int visible = byDirection(asteroid).size();
            if (visible > part1Res) {
                part1Res = visible;
                best = asteroid;
            }
        }
        Point station = best;

        // The n-th asteroid in a direction is vaporized on the n-th turn of the laser
        List<Shot> vaporized = new ArrayList<>();
        for (Map.Entry<Point, List<Point>> entry : byDirection(station).entrySet()) {
            List<Point> group = entry.getValue();
            group.sort(Comparator.comparingInt(asteroid -> Math.abs(asteroid.x - station.x) + Math.abs(asteroid.y - station.y)));
            for (int turn = 0; turn < group.size(); turn++) {
                vaporized.add(new Shot(turn, clockwiseAngle(entry.getKey()), group.get(turn)));
            }
        }
        vaporized.sort(Comparator.comparingInt(Shot::turn).thenComparingDouble(Shot::angle));

        int part2Res = 0;
        if (vaporized.size() >= 200) {
            Point asteroid = vaporized.get(199).asteroid;
            part2Res = asteroid.x * 100 + asteroid.y;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
