import java.nio.file.*;
import java.util.*;

public class Day25 {
    static Map<String, TreeSet<String>> graph = new TreeMap<>();

    // Shortest path that respects the wires already used in that direction
    static Map<String, String> findPath(String source, String target, Set<String> used) {
        Map<String, String> previous = new HashMap<>();
        previous.put(source, null);
        Deque<String> queue = new ArrayDeque<>(List.of(source));
        while (!queue.isEmpty()) {
            String curr = queue.poll();
            if (curr.equals(target)) break;
            for (String neighbour : graph.get(curr)) {
                if (!previous.containsKey(neighbour) && !used.contains(curr + "-" + neighbour)) {
                    previous.put(neighbour, curr);
                    queue.add(neighbour);
                }
            }
        }
        return previous;
    }

    // Maximum flow with wires of capacity 1. If only 3 paths exist, source and target
    // are on different sides of the cut, and the last search can only see the group
    // of the source. Returns -1 if they are on the same side
    static long groupSize(String source, String target) {
        Set<String> used = new HashSet<>();
        for (int i = 0; i < 3; i++) {
            Map<String, String> previous = findPath(source, target, used);
            String curr = target;
            while (previous.get(curr) != null) {
                String before = previous.get(curr);
                // Going back cancels the flow
                if (!used.remove(curr + "-" + before)) used.add(before + "-" + curr);
                curr = before;
            }
        }

        Map<String, String> reached = findPath(source, target, used);
        return reached.containsKey(target) ? -1 : reached.size();
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();

        for (String line : fileContent) {
            String[] parts = line.split(": ");
            for (String other : parts[1].split(" ")) {
                graph.computeIfAbsent(parts[0], key -> new TreeSet<>()).add(other);
                graph.computeIfAbsent(other, key -> new TreeSet<>()).add(parts[0]);
            }
        }

        long part1Res = 0;
        long part2Res = 0;

        List<String> names = new ArrayList<>(graph.keySet());
        for (String target : names.subList(1, names.size())) {
            long size = groupSize(names.get(0), target);
            if (size != -1) {
                part1Res = size * (names.size() - size);
                break;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
