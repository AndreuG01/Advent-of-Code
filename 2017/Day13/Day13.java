import java.nio.file.*;
import java.util.*;

public class Day13 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static boolean caught(int depth, int scanRange, int delay) {
        // A scanner is back at the top every 2 * (range - 1) picoseconds
        return (depth + delay) % (2 * (scanRange - 1)) == 0;
    }

    static boolean caughtAnywhere(List<int[]> layers, int delay) {
        for (int[] layer : layers) {
            if (caught(layer[0], layer[1], delay)) return true;
        }
        return false;
    }

    public static void main(String[] args) throws Exception {
        List<int[]> layers = new ArrayList<>();
        for (String line : readLines(args[0])) {
            String[] parts = line.split(": ");
            layers.add(new int[] {Integer.parseInt(parts[0]), Integer.parseInt(parts[1])});
        }

        int part1Res = 0;
        int part2Res = 0;

        for (int[] layer : layers) {
            if (caught(layer[0], layer[1], 0)) part1Res += layer[0] * layer[1];
        }

        while (caughtAnywhere(layers, part2Res)) part2Res++;

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
