import java.nio.file.*;
import java.util.*;

public class Day17 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        int steps = Integer.parseInt(readText(args[0]));

        List<Integer> buffer = new ArrayList<>(List.of(0));
        int position = 0;
        for (int value = 1; value < 2018; value++) {
            position = (position + steps) % buffer.size() + 1;
            buffer.add(position, value);
        }
        int part1Res = buffer.get((position + 1) % buffer.size());
        int part2Res = 0;

        // Part 2: 0 never moves from the front, so only inserts at position 1 matter
        // and the buffer itself is not needed
        position = 0;
        for (int value = 1; value <= 50000000; value++) {
            position = (position + steps) % value + 1;
            if (position == 1) part2Res = value;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
