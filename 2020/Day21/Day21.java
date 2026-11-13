import java.nio.file.*;
import java.util.*;

public class Day21 {
    public static void main(String[] args) throws Exception {
        List<String[]> foods = new ArrayList<>();
        // An allergen can only be in the ingredients that all its foods share
        Map<String, Set<String>> candidates = new TreeMap<>();

        for (String line : Files.readString(Path.of(args[0])).strip().split("\n")) {
            // e.g. "mxmxvkd kfcds sqjhc nhms (contains dairy, fish)"
            String[] parts = line.substring(0, line.length() - 1).split(" \\(contains ");
            String[] ingredients = parts[0].split(" ");
            foods.add(ingredients);
            for (String allergen : parts[1].split(", ")) {
                if (candidates.containsKey(allergen)) {
                    candidates.get(allergen).retainAll(List.of(ingredients));
                } else {
                    candidates.put(allergen, new HashSet<>(List.of(ingredients)));
                }
            }
        }

        Set<String> dangerous = new HashSet<>();
        for (Set<String> options : candidates.values()) dangerous.addAll(options);

        int part1Res = 0;
        for (String[] ingredients : foods) {
            for (String ingredient : ingredients) {
                if (!dangerous.contains(ingredient)) part1Res++;
            }
        }

        // Part 2: an allergen with only one ingredient left takes it from the others
        Map<String, String> found = new TreeMap<>();  // sorted by allergen
        while (found.size() < candidates.size()) {
            for (var entry : candidates.entrySet()) {
                if (entry.getValue().size() == 1) {
                    String ingredient = entry.getValue().iterator().next();
                    found.put(entry.getKey(), ingredient);
                    for (Set<String> other : candidates.values()) other.remove(ingredient);
                }
            }
        }

        String part2Res = String.join(",", found.values());

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
