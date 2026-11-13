import java.nio.file.*;
import java.util.*;

public class Day8 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int maxX, maxY;

    static void addIfInBounds(Set<Integer> antinodes, int x, int y) {
        if (x >= 0 && x <= maxX && y >= 0 && y <= maxY) antinodes.add(x * (maxY + 1) + y);
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);
        maxX = fileContent.size() - 1;
        maxY = fileContent.get(0).length() - 1;

        Map<Character, List<int[]>> antennas = new HashMap<>();
        for (int x = 0; x <= maxX; x++) {
            for (int y = 0; y <= maxY; y++) {
                char character = fileContent.get(x).charAt(y);
                if (character != '.') antennas.computeIfAbsent(character, key -> new ArrayList<>()).add(new int[] {x, y});
            }
        }

        int numGenerate = fileContent.size();
        Set<Integer> antinodes1 = new HashSet<>();
        Set<Integer> antinodes2 = new HashSet<>();
        for (List<int[]> vals : antennas.values()) {
            for (int i = 0; i < vals.size(); i++) {
                for (int j = i + 1; j < vals.size(); j++) {
                    int x1 = vals.get(i)[0], y1 = vals.get(i)[1];
                    int x2 = vals.get(j)[0], y2 = vals.get(j)[1];
                    int offsetX = x2 - x1, offsetY = y2 - y1;

                    addIfInBounds(antinodes1, x1 - offsetX, y1 - offsetY);
                    addIfInBounds(antinodes1, x2 + offsetX, y2 + offsetY);

                    for (int t = 0; t < numGenerate; t++) {
                        addIfInBounds(antinodes2, x1 - offsetX * t, y1 - offsetY * t);
                        addIfInBounds(antinodes2, x2 + offsetX * t, y2 + offsetY * t);
                    }
                }
            }
        }

        System.out.println("Part 1 res: " + antinodes1.size());
        System.out.println("Part 2 res: " + antinodes2.size());
    }
}
