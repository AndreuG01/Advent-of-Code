import java.nio.file.*;
import java.util.*;

public class Day2 {
    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();
        Map<String, Integer> maxBalls = Map.of("red", 12, "green", 13, "blue", 14);

        long part1Res = 0;
        long part2Res = 0;

        for (String line : fileContent) {
            String[] splitLine = line.split(":");
            int gameId = Integer.parseInt(splitLine[0].substring("Game ".length()));

            Map<String, Integer> most = new HashMap<>(Map.of("red", 0, "green", 0, "blue", 0));
            boolean valid = true;
            for (String items : splitLine[1].split("[;,]")) {
                String[] ballColors = items.strip().split(" ");
                int numBalls = Integer.parseInt(ballColors[0]);
                String color = ballColors[1];
                most.put(color, Math.max(most.get(color), numBalls));
                if (numBalls > maxBalls.get(color)) valid = false;
            }

            if (valid) part1Res += gameId;
            part2Res += (long) most.get("blue") * most.get("green") * most.get("red");
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
