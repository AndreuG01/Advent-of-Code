import java.nio.file.*;
import java.util.*;

public class Day22 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Point(int x, int y) {}
    record Node(int size, int used) {}
    record State(Point hole, Point data) {}

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int part1Res = 0;
        int part2Res = 0;

        Map<Point, Node> nodes = new HashMap<>();
        for (String line : fileContent) {
            if (line.startsWith("/dev")) {
                // e.g. "/dev/grid/node-x0-y0   10T    8T     2T   80%"
                String[] numbers = line.replaceAll("[^0-9]+", " ").trim().split(" ");
                nodes.put(new Point(Integer.parseInt(numbers[0]), Integer.parseInt(numbers[1])),
                          new Node(Integer.parseInt(numbers[2]), Integer.parseInt(numbers[3])));
            }
        }

        for (var a : nodes.entrySet()) {
            for (var b : nodes.entrySet()) {
                Node nodeA = a.getValue(), nodeB = b.getValue();
                if (!a.getKey().equals(b.getKey()) && nodeA.used() != 0 && nodeA.used() <= nodeB.size() - nodeB.used()) {
                    part1Res += 1;
                }
            }
        }

        // Part 2: there's only one empty node, and data can only move into it, so moving
        // data is the same as moving the hole. Nodes with more data than the hole's size
        // never fit anywhere: they are walls
        Point empty = null;
        int goalX = 0;
        for (var entry : nodes.entrySet()) {
            if (entry.getValue().used() == 0) empty = entry.getKey();
            if (entry.getKey().y() == 0) goalX = Math.max(goalX, entry.getKey().x());
        }
        int holeSize = nodes.get(empty).size();

        State start = new State(empty, new Point(goalX, 0));
        Map<State, Integer> steps = new HashMap<>();
        steps.put(start, 0);
        Deque<State> queue = new ArrayDeque<>();
        queue.add(start);
        Point origin = new Point(0, 0);
        int[][] neighbours = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        while (!queue.isEmpty()) {
            State state = queue.poll();
            if (state.data().equals(origin)) {
                part2Res = steps.get(state);
                break;
            }
            for (int[] move : neighbours) {
                Point next = new Point(state.hole().x() + move[0], state.hole().y() + move[1]);
                Node node = nodes.get(next);
                if (node != null && node.used() <= holeSize) {
                    // The data of next goes to the hole: if it's the goal data, it moves too
                    State newState = new State(next, next.equals(state.data()) ? state.hole() : state.data());
                    if (!steps.containsKey(newState)) {
                        steps.put(newState, steps.get(state) + 1);
                        queue.add(newState);
                    }
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
