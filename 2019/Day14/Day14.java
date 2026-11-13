import java.nio.file.*;
import java.util.*;

public class Day14 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Amount(long amount, String name) {}
    record Reaction(long quantity, List<Amount> needed) {}

    // reactions[chemical] = what it makes and what it needs
    static Map<String, Reaction> reactions = new HashMap<>();

    static Amount parseAmount(String text) {
        String[] parts = text.split(" ");
        return new Amount(Long.parseLong(parts[0]), parts[1]);
    }

    static long oreFor(long fuel) {
        long ore = 0;
        Map<String, Long> leftovers = new HashMap<>();
        ArrayDeque<Amount> pending = new ArrayDeque<>();
        pending.push(new Amount(fuel, "FUEL"));
        while (!pending.isEmpty()) {
            Amount next = pending.pop();
            long amount = next.amount;
            String chemical = next.name;
            if (chemical.equals("ORE")) {
                ore += amount;
                continue;
            }
            long leftover = leftovers.getOrDefault(chemical, 0L);
            long used = Math.min(amount, leftover);
            leftover -= used;
            amount -= used;
            if (amount == 0) {
                leftovers.put(chemical, leftover);
                continue;
            }
            Reaction reaction = reactions.get(chemical);
            long times = (amount + reaction.quantity - 1) / reaction.quantity;
            leftovers.put(chemical, leftover + times * reaction.quantity - amount);
            for (Amount ingredient : reaction.needed) {
                pending.push(new Amount(ingredient.amount * times, ingredient.name));
            }
        }
        return ore;
    }

    public static void main(String[] args) throws Exception {
        for (String line : readLines(args[0])) {
            String[] sides = line.split(" => ");
            Amount result = parseAmount(sides[1]);
            List<Amount> needed = new ArrayList<>();
            for (String ingredient : sides[0].split(", ")) needed.add(parseAmount(ingredient));
            reactions.put(result.name, new Reaction(result.amount, needed));
        }

        long part1Res = oreFor(1);

        // The ore grows with the fuel, so binary search the most fuel we can pay for
        long available = 1000000000000L;
        long low = 1, high = available;
        while (low < high) {
            long middle = (low + high + 1) / 2;
            if (oreFor(middle) <= available) low = middle;
            else high = middle - 1;
        }
        long part2Res = low;

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
