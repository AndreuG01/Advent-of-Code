import java.nio.file.*;
import java.util.*;

public class Day21 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static Map<String, String[]> monkeys = new HashMap<>();

    static long evaluate(String name) {
        String[] job = monkeys.get(name);
        if (job.length == 1) return Long.parseLong(job[0]);
        long left = evaluate(job[0]);
        long right = evaluate(job[2]);
        switch (job[1]) {
            case "+": return left + right;
            case "-": return left - right;
            case "*": return left * right;
            default: return left / right;
        }
    }

    static boolean dependsOnHuman(String name) {
        if (name.equals("humn")) return true;
        String[] job = monkeys.get(name);
        return job.length == 3 && (dependsOnHuman(job[0]) || dependsOnHuman(job[2]));
    }

    // Goes down the side with humn, undoing each operation so that name gives target
    static long solveHuman(String name, long target) {
        if (name.equals("humn")) return target;
        String[] job = monkeys.get(name);
        if (dependsOnHuman(job[0])) {
            long right = evaluate(job[2]);
            switch (job[1]) {
                case "+": return solveHuman(job[0], target - right);
                case "-": return solveHuman(job[0], target + right);
                case "*": return solveHuman(job[0], target / right);
                default: return solveHuman(job[0], target * right);
            }
        }
        long left = evaluate(job[0]);
        switch (job[1]) {
            case "+": return solveHuman(job[2], target - left);
            case "-": return solveHuman(job[2], left - target);
            case "*": return solveHuman(job[2], target / left);
            default: return solveHuman(job[2], left / target);
        }
    }

    public static void main(String[] args) throws Exception {
        for (String line : readLines(args[0])) {
            String[] parts = line.split(": ");
            monkeys.put(parts[0], parts[1].split(" "));
        }

        long part1Res = evaluate("root");

        String[] root = monkeys.get("root");
        long part2Res = dependsOnHuman(root[0]) ? solveHuman(root[0], evaluate(root[2])) : solveHuman(root[2], evaluate(root[0]));

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
