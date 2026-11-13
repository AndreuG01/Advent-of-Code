import java.nio.file.*;
import java.util.*;

public class Day23 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static Map<String, Set<String>> connections = new TreeMap<>();
    static List<Set<String>> cliques = new ArrayList<>();

    static Set<String> intersection(Set<String> a, Set<String> b) {
        Set<String> res = new TreeSet<>(a);
        res.retainAll(b);
        return res;
    }

    // Bron-Kerbosch builds every maximal group by extending the current one with
    // candidates connected to all its members. Picking a pivot avoids trying
    // candidates that would only lead to groups already found through the pivot.
    static void bronKerbosch(Set<String> group, Set<String> candidates, Set<String> excluded) {
        if (candidates.isEmpty() && excluded.isEmpty()) {
            cliques.add(group);
            return;
        }
        Set<String> nodes = new TreeSet<>(candidates);
        nodes.addAll(excluded);
        String pivot = null;
        int pivotNeighbours = -1;
        for (String node : nodes) {
            int neighbours = intersection(connections.get(node), candidates).size();
            if (neighbours > pivotNeighbours) {
                pivot = node;
                pivotNeighbours = neighbours;
            }
        }

        Set<String> toTry = new TreeSet<>(candidates);
        toTry.removeAll(connections.get(pivot));
        for (String node : toTry) {
            Set<String> extended = new TreeSet<>(group);
            extended.add(node);
            bronKerbosch(extended, intersection(candidates, connections.get(node)), intersection(excluded, connections.get(node)));
            candidates.remove(node);
            excluded.add(node);
        }
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        for (String line : fileContent) {
            String[] parts = line.split("-");
            connections.computeIfAbsent(parts[0], key -> new TreeSet<>()).add(parts[1]);
            connections.computeIfAbsent(parts[1], key -> new TreeSet<>()).add(parts[0]);
        }

        // For every computer, any two of its neighbours that are also connected to
        // each other form a triangle with it. Only looking at triangles in
        // alphabetical order removes the duplicates found from each of the three corners.
        int part1Res = 0;
        for (String computer : connections.keySet()) {
            for (String a : connections.get(computer)) {
                for (String b : connections.get(computer)) {
                    if (computer.compareTo(a) < 0 && a.compareTo(b) < 0 && connections.get(a).contains(b)) {
                        if (computer.startsWith("t") || a.startsWith("t") || b.startsWith("t")) part1Res++;
                    }
                }
            }
        }
        System.out.println("Part 1 res: " + part1Res);

        // Part 2: the LAN party is the largest group where everyone is connected to
        // everyone else (the maximum clique)
        bronKerbosch(new TreeSet<>(), new TreeSet<>(connections.keySet()), new TreeSet<>());
        Set<String> lanParty = Set.of();
        for (Set<String> clique : cliques) {
            if (clique.size() > lanParty.size()) lanParty = clique;
        }

        System.out.println("Part 2 res: " + String.join(",", lanParty));
    }
}
