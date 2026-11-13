import java.nio.file.*;
import java.util.*;

public class Day18 {
    record Step(char direction, long meters) {}

    // Shoelace formula for the area inside the path, and Pick's theorem to add the
    // outer half of the trench
    static long lagoonSize(List<Step> plan) {
        long row = 0, col = 0, area = 0, perimeter = 0;
        for (Step step : plan) {
            long newRow = row + (step.direction == 'D' ? step.meters : step.direction == 'U' ? -step.meters : 0);
            long newCol = col + (step.direction == 'R' ? step.meters : step.direction == 'L' ? -step.meters : 0);
            area += row * newCol - newRow * col;
            perimeter += step.meters;
            row = newRow;
            col = newCol;
        }
        return Math.abs(area) / 2 + perimeter / 2 + 1;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();

        List<Step> plan = new ArrayList<>();
        List<Step> hexPlan = new ArrayList<>();
        for (String line : fileContent) {
            String[] words = line.split(" ");
            plan.add(new Step(words[0].charAt(0), Long.parseLong(words[1])));

            // Part 2: (#70c710) means 0x70c71 meters in direction 0
            String color = words[2];
            hexPlan.add(new Step("RDLU".charAt(color.charAt(7) - '0'), Long.parseLong(color.substring(2, 7), 16)));
        }

        System.out.println("Part 1 res: " + lagoonSize(plan));
        System.out.println("Part 2 res: " + lagoonSize(hexPlan));
    }
}
