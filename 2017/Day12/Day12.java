import java.nio.file.*;
import java.util.*;

public class Day12 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static Map<Integer, List<Integer>> pipes = new HashMap<>();

    static Set<Integer> findGroup(int start) {
        Set<Integer> group = new HashSet<>(List.of(start));
        Deque<Integer> pending = new ArrayDeque<>(List.of(start));
        while (!pending.isEmpty()) {
            for (int other : pipes.get(pending.pop())) {
                if (group.add(other)) pending.push(other);
            }
        }
        return group;
    }

    public static void main(String[] args) throws Exception {
        for (String line : readLines(args[0])) {
            // e.g. "2 <-> 0, 3, 4"
            String[] parts = line.split(" <-> ");
            List<Integer> others = new ArrayList<>();
            for (String other : parts[1].split(", ")) others.add(Integer.parseInt(other));
            pipes.put(Integer.parseInt(parts[0]), others);
        }

        int part1Res = findGroup(0).size();
        int part2Res = 0;

        TreeSet<Integer> pendingPrograms = new TreeSet<>(pipes.keySet());
        while (!pendingPrograms.isEmpty()) {
            pendingPrograms.removeAll(findGroup(pendingPrograms.first()));
            part2Res++;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
