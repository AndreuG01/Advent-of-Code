import java.nio.file.*;
import java.util.*;

public class Day15 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static long firstTime(List<int[]> discs) {
        long time = 0;
        long step = 1;
        for (int i = 0; i < discs.size(); i++) {
            int positions = discs.get(i)[0], start = discs.get(i)[1];
            // The capsule reaches disc i at time + i + 1. Moving by the product of the
            // sizes of the discs already solved keeps those at position 0
            while ((start + time + i + 1) % positions != 0) time += step;
            step *= positions;
        }
        return time;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        List<int[]> discs = new ArrayList<>();
        for (String line : fileContent) {
            // e.g. "Disc #1 has 5 positions; at time=0, it is at position 4."
            String[] words = line.replace(".", "").split(" ");
            discs.add(new int[] {Integer.parseInt(words[3]), Integer.parseInt(words[11])});
        }

        System.out.println("Part 1 res: " + firstTime(discs));
        discs.add(new int[] {11, 0});
        System.out.println("Part 2 res: " + firstTime(discs));
    }
}
