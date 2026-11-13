import java.nio.file.*;
import java.util.*;

public class Day24 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static List<int[]> components = new ArrayList<>();
    static boolean[] used;
    static int part1Res = 0;
    static int longest = 0;
    static int part2Res = 0;

    static void build(int port, int length, int strength) {
        part1Res = Math.max(part1Res, strength);
        if (length > longest || (length == longest && strength > part2Res)) {
            longest = length;
            part2Res = strength;
        }

        for (int i = 0; i < components.size(); i++) {
            int a = components.get(i)[0], b = components.get(i)[1];
            if (used[i] || (port != a && port != b)) continue;
            used[i] = true;
            build(port == a ? b : a, length + 1, strength + a + b);
            used[i] = false;
        }
    }

    public static void main(String[] args) throws Exception {
        for (String line : readLines(args[0])) {
            String[] ports = line.split("/");
            components.add(new int[] {Integer.parseInt(ports[0]), Integer.parseInt(ports[1])});
        }
        used = new boolean[components.size()];

        build(0, 0, 0);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
