import java.nio.file.*;
import java.util.*;

public class Day16 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int[][] dist;
    static List<Integer> useful = new ArrayList<>();  // the valves with flow
    static List<Integer> flows = new ArrayList<>();

    // Tries every order of opening valves, keeping the best pressure for each set of opened valves
    static void search(int valve, int timeLeft, int opened, int pressure, Map<Integer, Integer> best) {
        best.merge(opened, pressure, Math::max);
        for (int i = 0; i < useful.size(); i++) {
            if ((opened & (1 << i)) != 0) continue;
            int target = useful.get(i);
            int remaining = timeLeft - dist[valve][target] - 1;
            if (remaining <= 0) continue;
            search(target, remaining, opened | (1 << i), pressure + remaining * flows.get(target), best);
        }
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        Map<String, Integer> index = new HashMap<>();
        List<String[]> tunnels = new ArrayList<>();
        for (String line : fileContent) {
            // "Valve AA has flow rate=0; tunnels lead to valves DD, II, BB"
            String[] words = line.replace(",", "").split(" ");
            index.put(words[1], flows.size());
            flows.add(Integer.parseInt(words[4].replace("rate=", "").replace(";", "")));
            tunnels.add(Arrays.copyOfRange(words, 9, words.length));
        }

        // Floyd-Warshall: time from every valve to every other one
        int n = flows.size();
        dist = new int[n][n];
        for (int i = 0; i < n; i++) {
            Arrays.fill(dist[i], 1000000);
            dist[i][i] = 0;
            for (String name : tunnels.get(i)) dist[i][index.get(name)] = 1;
        }
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    dist[i][j] = Math.min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }

        for (int i = 0; i < n; i++) {
            if (flows.get(i) > 0) useful.add(i);
        }

        Map<Integer, Integer> bestAlone = new HashMap<>();
        search(index.get("AA"), 30, 0, 0, bestAlone);
        int part1Res = Collections.max(bestAlone.values());

        // Part 2: you and the elephant open different valves, so look for two sets with nothing in common
        Map<Integer, Integer> bestPair = new HashMap<>();
        search(index.get("AA"), 26, 0, 0, bestPair);
        List<Map.Entry<Integer, Integer>> options = new ArrayList<>(bestPair.entrySet());
        int part2Res = 0;
        for (int i = 0; i < options.size(); i++) {
            for (int j = i; j < options.size(); j++) {
                if ((options.get(i).getKey() & options.get(j).getKey()) == 0) {
                    part2Res = Math.max(part2Res, options.get(i).getValue() + options.get(j).getValue());
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
