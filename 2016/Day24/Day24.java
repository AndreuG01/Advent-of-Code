import java.nio.file.*;
import java.util.*;

public class Day24 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Point(int x, int y) {}

    static List<String> grid;

    static Map<Point, Integer> distancesFrom(Point start) {
        Map<Point, Integer> steps = new HashMap<>();
        steps.put(start, 0);
        Deque<Point> queue = new ArrayDeque<>();
        queue.add(start);
        int[][] neighbours = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        while (!queue.isEmpty()) {
            Point place = queue.poll();
            for (int[] move : neighbours) {
                Point next = new Point(place.x() + move[0], place.y() + move[1]);
                if (grid.get(next.y()).charAt(next.x()) != '#' && !steps.containsKey(next)) {
                    steps.put(next, steps.get(place) + 1);
                    queue.add(next);
                }
            }
        }
        return steps;
    }

    static List<List<Character>> permutations(List<Character> items) {
        if (items.size() <= 1) return List.of(items);
        List<List<Character>> result = new ArrayList<>();
        for (int i = 0; i < items.size(); i++) {
            List<Character> rest = new ArrayList<>(items);
            Character first = rest.remove(i);
            for (List<Character> order : permutations(rest)) {
                List<Character> route = new ArrayList<>();
                route.add(first);
                route.addAll(order);
                result.add(route);
            }
        }
        return result;
    }

    public static void main(String[] args) throws Exception {
        grid = readLines(args[0]);

        Map<Character, Point> locations = new TreeMap<>();
        for (int y = 0; y < grid.size(); y++) {
            for (int x = 0; x < grid.get(y).length(); x++) {
                char c = grid.get(y).charAt(x);
                if (Character.isDigit(c)) locations.put(c, new Point(x, y));
            }
        }

        // Walk the maze once per location, and the rest is the travelling salesman
        // problem with only a few places
        Map<String, Integer> distances = new HashMap<>();
        for (var entry : locations.entrySet()) {
            Map<Point, Integer> steps = distancesFrom(entry.getValue());
            for (var other : locations.entrySet()) {
                distances.put("" + entry.getKey() + other.getKey(), steps.get(other.getValue()));
            }
        }

        List<Character> others = new ArrayList<>(locations.keySet());
        others.remove(Character.valueOf('0'));

        int part1Res = Integer.MAX_VALUE;
        int part2Res = Integer.MAX_VALUE;
        for (List<Character> order : permutations(others)) {
            char current = '0';
            int length = 0;
            for (char next : order) {
                length += distances.get("" + current + next);
                current = next;
            }
            part1Res = Math.min(part1Res, length);
            part2Res = Math.min(part2Res, length + distances.get("" + current + '0'));
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
