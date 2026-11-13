import java.nio.file.*;
import java.util.*;

public class Day6 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int findMarker(String s, int size) {
        for (int i = 0; i < s.length() - size; i++) {
            if (s.substring(i, i + size).chars().distinct().count() == size) return i + size;
        }
        return 0;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        // The example has several signals, one per line
        for (String line : fileContent) {
            System.out.println("Part 1 res: " + findMarker(line, 4));
            System.out.println("Part 2 res: " + findMarker(line, 14));
        }
    }
}
