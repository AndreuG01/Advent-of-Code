import java.nio.file.*;
import java.util.*;

public class Day7 {
    record Bag(int amount, String colour) {}

    // rules[colour] = list of (amount, inner colour)
    static Map<String, List<Bag>> rules = new HashMap<>();
    static Map<String, Boolean> memo = new HashMap<>();

    static boolean containsGold(String colour) {
        if (memo.containsKey(colour)) return memo.get(colour);
        boolean res = false;
        for (Bag bag : rules.get(colour)) {
            if (bag.colour().equals("shiny gold") || containsGold(bag.colour())) res = true;
        }
        memo.put(colour, res);
        return res;
    }

    static long bagsInside(String colour) {
        long res = 0;
        for (Bag bag : rules.get(colour)) res += bag.amount() * (1 + bagsInside(bag.colour()));
        return res;
    }

    public static void main(String[] args) throws Exception {
        for (String line : Files.readString(Path.of(args[0])).strip().split("\n")) {
            // e.g. "light red bags contain 1 bright white bag, 2 muted yellow bags."
            String[] parts = line.substring(0, line.length() - 1).split(" bags contain ");
            List<Bag> bags = new ArrayList<>();
            if (!parts[1].equals("no other bags")) {
                for (String bag : parts[1].split(", ")) {
                    String[] words = bag.split(" ");
                    bags.add(new Bag(Integer.parseInt(words[0]), words[1] + " " + words[2]));
                }
            }
            rules.put(parts[0], bags);
        }

        int part1Res = 0;
        for (String colour : rules.keySet()) {
            if (containsGold(colour)) part1Res++;
        }
        long part2Res = bagsInside("shiny gold");

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
