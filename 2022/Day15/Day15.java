import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class Day15 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    // Every number in the text, with its sign
    static List<Long> numbers(String text) {
        List<Long> nums = new ArrayList<>();
        Matcher matcher = Pattern.compile("-?[0-9]+").matcher(text);
        while (matcher.find()) nums.add(Long.parseLong(matcher.group()));
        return nums;
    }

    record Sensor(long x, long y, long beaconX, long beaconY, long radius) {}

    static boolean covered(List<Sensor> sensors, long x, long y) {
        for (Sensor sensor : sensors) {
            if (Math.abs(sensor.x() - x) + Math.abs(sensor.y() - y) <= sensor.radius()) return true;
        }
        return false;
    }

    public static void main(String[] args) throws Exception {
        List<Sensor> sensors = new ArrayList<>();
        for (String line : readLines(args[0])) {
            List<Long> nums = numbers(line);
            long radius = Math.abs(nums.get(0) - nums.get(2)) + Math.abs(nums.get(1) - nums.get(3));
            sensors.add(new Sensor(nums.get(0), nums.get(1), nums.get(2), nums.get(3), radius));
        }

        boolean isExample = args[0].contains("example");
        long targetY = isExample ? 10 : 2000000;
        long limit = isExample ? 20 : 4000000;

        // Part 1: join the ranges each sensor covers in the row
        List<long[]> ranges = new ArrayList<>();
        for (Sensor sensor : sensors) {
            long reach = sensor.radius() - Math.abs(sensor.y() - targetY);
            if (reach >= 0) ranges.add(new long[] {sensor.x() - reach, sensor.x() + reach});
        }
        ranges.sort(Comparator.comparingLong(range -> range[0]));

        long part1Res = 0;
        long coveredTo = Long.MIN_VALUE + 1;
        for (long[] range : ranges) {
            long from = Math.max(range[0], coveredTo + 1);
            if (from <= range[1]) {
                part1Res += range[1] - from + 1;
                coveredTo = range[1];
            }
        }
        Set<Long> beaconsInRow = new HashSet<>();
        for (Sensor sensor : sensors) {
            if (sensor.beaconY() == targetY) beaconsInRow.add(sensor.beaconX());
        }
        part1Res -= beaconsInRow.size();

        // Part 2: there is only one free spot, so it touches the outside edge of several sensors.
        // Those edges are diagonals, y = x + a or y = -x + b, so try where they cross.
        List<Long> rising = new ArrayList<>();
        List<Long> falling = new ArrayList<>();
        for (Sensor sensor : sensors) {
            long edge = sensor.radius() + 1;
            rising.add(sensor.y() - sensor.x() + edge);
            rising.add(sensor.y() - sensor.x() - edge);
            falling.add(sensor.y() + sensor.x() + edge);
            falling.add(sensor.y() + sensor.x() - edge);
        }

        long part2Res = 0;
        for (long a : rising) {
            for (long b : falling) {
                if ((b - a) % 2 != 0) continue;
                long x = (b - a) / 2;
                long y = (a + b) / 2;
                if (x >= 0 && x <= limit && y >= 0 && y <= limit && !covered(sensors, x, y)) {
                    part2Res = x * 4000000 + y;
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
