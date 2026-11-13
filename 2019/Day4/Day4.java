import java.nio.file.*;
import java.util.*;

public class Day4 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static List<Integer> groupSizes(String password) {
        // The digits never decrease, so equal digits are always next to each other
        List<Integer> sizes = new ArrayList<>(List.of(1));
        for (int i = 1; i < password.length(); i++) {
            if (password.charAt(i) == password.charAt(i - 1)) sizes.set(sizes.size() - 1, sizes.get(sizes.size() - 1) + 1);
            else sizes.add(1);
        }
        return sizes;
    }

    static boolean neverDecreases(String password) {
        for (int i = 1; i < password.length(); i++) {
            if (password.charAt(i) < password.charAt(i - 1)) return false;
        }
        return true;
    }

    public static void main(String[] args) throws Exception {
        String[] range = readText(args[0]).split("-");
        int low = Integer.parseInt(range[0]), high = Integer.parseInt(range[1]);

        int part1Res = 0;
        int part2Res = 0;
        for (int number = low; number <= high; number++) {
            String password = String.valueOf(number);
            if (!neverDecreases(password)) continue;
            List<Integer> sizes = groupSizes(password);
            if (Collections.max(sizes) >= 2) part1Res++;
            if (sizes.contains(2)) part2Res++;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
