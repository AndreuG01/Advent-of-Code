import java.nio.file.*;
import java.util.*;

public class Day6 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    // parents[x] = the object that x orbits
    static Map<String, String> parents = new HashMap<>();

    static List<String> pathToCom(String name) {
        List<String> path = new ArrayList<>();
        while (parents.containsKey(name)) {
            name = parents.get(name);
            path.add(name);
        }
        return path;
    }

    public static void main(String[] args) throws Exception {
        for (String line : readLines(args[0])) {
            String[] parts = line.split("\\)");
            parents.put(parts[1], parts[0]);
        }

        int part1Res = 0;
        int part2Res = 0;
        for (String name : parents.keySet()) part1Res += pathToCom(name).size();

        // The transfers go up to the first common object and back down
        if (parents.containsKey("YOU") && parents.containsKey("SAN")) {
            Set<String> you = new HashSet<>(pathToCom("YOU"));
            Set<String> santa = new HashSet<>(pathToCom("SAN"));
            Set<String> common = new HashSet<>(you);
            common.retainAll(santa);
            part2Res = you.size() + santa.size() - 2 * common.size();
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
