import java.nio.file.*;
import java.util.*;

public class Day25 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        List<int[]> locks = new ArrayList<>();
        List<int[]> keys = new ArrayList<>();
        int space = 0;
        for (String block : fileContent.split("\n\n")) {
            String[] schematic = block.split("\n");
            // Height of each column, not counting the full row at the top (locks) or
            // at the bottom (keys)
            int[] heights = new int[schematic[0].length()];
            Arrays.fill(heights, -1);
            for (String row : schematic) {
                for (int col = 0; col < row.length(); col++) {
                    if (row.charAt(col) == '#') heights[col]++;
                }
            }
            if (schematic[0].charAt(0) == '#') locks.add(heights);
            else keys.add(heights);
            // The space a pin and a key can share is everything between the top and bottom rows
            space = schematic.length - 2;
        }

        int part1Res = 0;
        for (int[] lock : locks) {
            for (int[] key : keys) {
                boolean fits = true;
                for (int col = 0; col < lock.length; col++) {
                    if (lock[col] + key[col] > space) fits = false;
                }
                if (fits) part1Res++;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
    }
}
