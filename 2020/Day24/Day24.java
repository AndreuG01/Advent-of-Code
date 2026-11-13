import java.nio.file.*;
import java.util.*;

public class Day24 {
    // Hexagons fit in a normal grid if ne and sw are diagonals of it
    static final Map<String, int[]> DIRECTIONS = Map.of("e", new int[]{1, 0}, "w", new int[]{-1, 0}, "ne", new int[]{1, -1},
                                                        "nw", new int[]{0, -1}, "se", new int[]{0, 1}, "sw", new int[]{-1, 1});
    // Each tile is stored as one number, so it can go in a Set
    static final int WIDTH = 1024;

    static int findTile(String line) {
        int x = 0, y = 0;
        int i = 0;
        while (i < line.length()) {
            // n and s always go with the next letter
            int size = line.charAt(i) == 'n' || line.charAt(i) == 's' ? 2 : 1;
            int[] step = DIRECTIONS.get(line.substring(i, i + size));
            x += step[0];
            y += step[1];
            i += size;
        }
        return (x + WIDTH / 2) * WIDTH + y + WIDTH / 2;
    }

    public static void main(String[] args) throws Exception {
        Set<Integer> black = new HashSet<>();
        for (String line : Files.readString(Path.of(args[0])).strip().split("\n")) {
            int tile = findTile(line);
            if (!black.remove(tile)) black.add(tile);  // flips the tile
        }

        int part1Res = black.size();

        // Part 2: only the black tiles are stored, and each one adds 1 to its neighbours
        for (int day = 0; day < 100; day++) {
            Map<Integer, Integer> counts = new HashMap<>();
            for (int tile : black) {
                for (int[] direction : DIRECTIONS.values()) counts.merge(tile + direction[0] * WIDTH + direction[1], 1, Integer::sum);
            }
            Set<Integer> newBlack = new HashSet<>();
            for (var entry : counts.entrySet()) {
                int count = entry.getValue();
                if (count == 2 || (count == 1 && black.contains(entry.getKey()))) newBlack.add(entry.getKey());
            }
            black = newBlack;
        }
        int part2Res = black.size();

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
