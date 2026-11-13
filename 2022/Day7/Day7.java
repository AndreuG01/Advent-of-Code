import java.nio.file.*;
import java.util.*;

public class Day7 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static class Directory {
        Directory parent;
        Map<String, Directory> dirs = new HashMap<>();  // Names repeat in different places of the tree, so only look among the children
        List<Integer> files = new ArrayList<>();

        Directory(Directory parent) {
            this.parent = parent;
        }

        int sizeFilesDir(List<Integer> allSizes) {
            int res = 0;
            for (int file : files) res += file;
            for (Directory child : dirs.values()) res += child.sizeFilesDir(allSizes);
            allSizes.add(res);
            return res;
        }
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        Directory root = new Directory(null);
        Directory currDir = root;

        for (String line : fileContent) {
            String[] parts = line.split(" ");
            if (parts[0].equals("$")) {
                if (parts[1].equals("cd")) {
                    if (parts[2].equals("/")) currDir = root;
                    else if (parts[2].equals("..")) currDir = currDir.parent;
                    else currDir = currDir.dirs.get(parts[2]);
                }
            } else if (parts[0].equals("dir")) {
                currDir.dirs.put(parts[1], new Directory(currDir));
            } else {
                currDir.files.add(Integer.parseInt(parts[0]));
            }
        }

        List<Integer> allSizes = new ArrayList<>();
        int used = root.sizeFilesDir(allSizes);

        int part1Res = 0;
        for (int size : allSizes) {
            if (size <= 100000) part1Res += size;
        }

        // The disk has 70000000, and the update needs 30000000 free
        int toFree = 30000000 - (70000000 - used);
        int part2Res = used;
        for (int size : allSizes) {
            if (size >= toFree) part2Res = Math.min(part2Res, size);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
