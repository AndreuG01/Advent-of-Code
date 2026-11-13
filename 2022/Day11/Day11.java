import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class Day11 {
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

    static class Monkey {
        List<Long> items;
        String[] operation;
        long divisibleTest;
        int trueDest;
        int falseDest;
        long inspectItems = 0;

        Monkey(String text) {
            String[] lines = text.split("\n");
            items = new ArrayList<>(numbers(lines[1]));
            operation = lines[2].split("= ")[1].split(" ");
            divisibleTest = numbers(lines[3]).get(0);
            trueDest = numbers(lines[4]).get(0).intValue();
            falseDest = numbers(lines[5]).get(0).intValue();
        }

        long computeLevel(long worryLevel) {
            long one = operation[0].equals("old") ? worryLevel : Long.parseLong(operation[0]);
            long two = operation[2].equals("old") ? worryLevel : Long.parseLong(operation[2]);
            return operation[1].equals("+") ? one + two : one * two;
        }
    }

    static long computeMonkeys(String fileContent, boolean partA) {
        List<Monkey> monkeys = new ArrayList<>();
        for (String text : fileContent.split("\n\n")) monkeys.add(new Monkey(text));

        long mod = 1;
        for (Monkey monkey : monkeys) mod *= monkey.divisibleTest;

        for (int round = 0; round < (partA ? 20 : 10000); round++) {
            for (Monkey monkey : monkeys) {
                for (long item : monkey.items) {
                    long worryLevel = monkey.computeLevel(item);
                    if (partA) worryLevel /= 3;
                    else worryLevel %= mod;

                    int dest = worryLevel % monkey.divisibleTest == 0 ? monkey.trueDest : monkey.falseDest;
                    monkeys.get(dest).items.add(worryLevel);
                    monkey.inspectItems += 1;
                }
                monkey.items = new ArrayList<>();
            }
        }

        List<Long> inspected = new ArrayList<>();
        for (Monkey monkey : monkeys) inspected.add(monkey.inspectItems);
        Collections.sort(inspected);
        return inspected.get(inspected.size() - 1) * inspected.get(inspected.size() - 2);
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        long part1Res = computeMonkeys(fileContent, true);
        long part2Res = computeMonkeys(fileContent, false);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
