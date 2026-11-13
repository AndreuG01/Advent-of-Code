import java.nio.file.*;
import java.util.*;

public class Day24 {
    static String inputPath;

    static String readText() throws Exception {
        return Files.readString(Path.of(inputPath)).stripTrailing();
    }

    static List<String> readLines() throws Exception {
        return readText().lines().toList();
    }

    // Every integer in a line, with its sign when it has one
    static long[] numbersIn(String line) {
        List<Long> numbers = new ArrayList<>();
        int i = 0;
        while (i < line.length()) {
            boolean negative = line.charAt(i) == '-' && i + 1 < line.length() && Character.isDigit(line.charAt(i + 1));
            if (Character.isDigit(line.charAt(i)) || negative) {
                int end = i + (negative ? 1 : 0);
                long value = 0;
                while (end < line.length() && Character.isDigit(line.charAt(end))) {
                    value = value * 10 + line.charAt(end) - '0';
                    end++;
                }
                numbers.add(negative ? -value : value);
                i = end;
            } else {
                i++;
            }
        }
        return numbers.stream().mapToLong(Long::longValue).toArray();
    }

    static String fileContent;

    static class Group {
        String army;
        long units, hp, damage, initiative;
        String damageType;
        Set<String> weak = new HashSet<>();
        Set<String> immune = new HashSet<>();

        Group(String army, String line) {
            this.army = army;
            long[] numbers = numbersIn(line);
            units = numbers[0];
            hp = numbers[1];
            damage = numbers[2];
            initiative = numbers[3];

            List<String> words = List.of(line.split(" "));
            damageType = words.get(words.indexOf("damage") - 1);

            int open = line.indexOf('('), close = line.indexOf(')');
            if (open >= 0) {
                for (String trait : line.substring(open + 1, close).split("; ")) {
                    String[] parts = trait.split(" to ");
                    Set<String> types = new HashSet<>(List.of(parts[1].split(", ")));
                    if (parts[0].equals("weak")) {
                        weak = types;
                    } else {
                        immune = types;
                    }
                }
            }
        }

        long effectivePower() {
            return units * damage;
        }

        long damageTo(Group other) {
            if (other.immune.contains(damageType)) return 0;
            if (other.weak.contains(damageType)) return 2 * effectivePower();
            return effectivePower();
        }
    }

    static List<Group> readGroups(long boost) {
        List<Group> groups = new ArrayList<>();
        for (String block : fileContent.split("\n\n")) {
            String[] lines = block.split("\n");
            String army = lines[0].substring(0, lines[0].length() - 1);
            for (int i = 1; i < lines.length; i++) {
                Group group = new Group(army, lines[i]);
                if (army.equals("Immune System")) group.damage += boost;
                groups.add(group);
            }
        }
        return groups;
    }

    // Returns the units left of the winning army, positive for the immune system,
    // negative for the infection and 0 if nobody can win
    static long fight(long boost) {
        List<Group> groups = readGroups(boost);
        while (groups.stream().map(group -> group.army).distinct().count() == 2) {
            // Target selection
            List<Group> order = new ArrayList<>(groups);
            order.sort(Comparator.comparingLong((Group group) -> -group.effectivePower()).thenComparingLong(group -> -group.initiative));
            Map<Group, Group> targets = new HashMap<>();
            Set<Group> chosen = new HashSet<>();
            for (Group group : order) {
                Group target = null;
                for (Group other : groups) {
                    if (other.army.equals(group.army) || chosen.contains(other) || group.damageTo(other) <= 0) continue;
                    if (target == null || Arrays.compare(
                            new long[] {group.damageTo(other), other.effectivePower(), other.initiative},
                            new long[] {group.damageTo(target), target.effectivePower(), target.initiative}) > 0) {
                        target = other;
                    }
                }
                if (target != null) {
                    targets.put(group, target);
                    chosen.add(target);
                }
            }

            // Attacking
            order.sort(Comparator.comparingLong(group -> -group.initiative));
            long killed = 0;
            for (Group group : order) {
                Group target = targets.get(group);
                if (group.units > 0 && target != null) {
                    long losses = Math.min(group.damageTo(target) / target.hp, target.units);
                    target.units -= losses;
                    killed += losses;
                }
            }

            // Neither side can hurt the other any more
            if (killed == 0) return 0;
            groups.removeIf(group -> group.units <= 0);
        }

        long units = groups.stream().mapToLong(group -> group.units).sum();
        return groups.get(0).army.equals("Immune System") ? units : -units;
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        fileContent = readText();

        long part1Res = Math.abs(fight(0));

        long part2Res = 0;
        for (long boost = 1;; boost++) {
            long units = fight(boost);
            if (units > 0) {
                part2Res = units;
                break;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
