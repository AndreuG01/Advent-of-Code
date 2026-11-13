import java.nio.file.*;
import java.util.*;

public class Day1 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static long fuelFor(long mass) {
        return mass / 3 - 2;
    }

    static long totalFuel(long mass) {
        // The fuel also has mass, so keep adding fuel until it needs none
        long total = 0;
        long fuel = fuelFor(mass);
        while (fuel > 0) {
            total += fuel;
            fuel = fuelFor(fuel);
        }
        return total;
    }

    public static void main(String[] args) throws Exception {
        long part1Res = 0;
        long part2Res = 0;
        for (String line : readLines(args[0])) {
            part1Res += fuelFor(Long.parseLong(line));
            part2Res += totalFuel(Long.parseLong(line));
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
