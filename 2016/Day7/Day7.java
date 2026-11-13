import java.nio.file.*;
import java.util.*;

public class Day7 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static boolean hasAbba(String s) {
        for (int i = 0; i + 3 < s.length(); i++) {
            if (s.charAt(i) == s.charAt(i + 3) && s.charAt(i + 1) == s.charAt(i + 2) && s.charAt(i) != s.charAt(i + 1)) {
                return true;
            }
        }
        return false;
    }

    static boolean supportsTls(List<String> supernets, List<String> hypernets) {
        return supernets.stream().anyMatch(Day7::hasAbba) && hypernets.stream().noneMatch(Day7::hasAbba);
    }

    static boolean supportsSsl(List<String> supernets, List<String> hypernets) {
        for (String part : supernets) {
            for (int i = 0; i + 2 < part.length(); i++) {
                char a = part.charAt(i), b = part.charAt(i + 1), c = part.charAt(i + 2);
                if (a != c || a == b) continue;
                String bab = "" + b + a + b;
                if (hypernets.stream().anyMatch(hypernet -> hypernet.contains(bab))) return true;
            }
        }
        return false;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int part1Res = 0;
        int part2Res = 0;

        for (String line : fileContent) {
            // Splitting on the brackets leaves the hypernet sequences at the odd positions
            String[] parts = line.split("\\[|\\]");
            List<String> supernets = new ArrayList<>();
            List<String> hypernets = new ArrayList<>();
            for (int i = 0; i < parts.length; i++) {
                (i % 2 == 0 ? supernets : hypernets).add(parts[i]);
            }
            if (supportsTls(supernets, hypernets)) part1Res += 1;
            if (supportsSsl(supernets, hypernets)) part2Res += 1;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
