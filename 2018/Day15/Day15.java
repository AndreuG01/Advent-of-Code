import java.nio.file.*;
import java.util.*;

public class Day15 {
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

    // Positions are row * WIDTH + column, so comparing them is comparing in reading order
    static final int WIDTH = 1000;
    static final int[] ADJACENT = {-WIDTH, -1, 1, WIDTH};  // also in reading order
    static List<String> lines;

    static class Unit {
        char kind;
        int pos;
        int attack;
        int hp = 200;

        Unit(char kind, int pos, int attack) {
            this.kind = kind;
            this.pos = pos;
            this.attack = attack;
        }
    }

    static Map<Integer, Integer> distancesFrom(int start, Set<Integer> walls, Set<Integer> occupied) {
        Map<Integer, Integer> distances = new HashMap<>();
        distances.put(start, 0);
        ArrayDeque<Integer> queue = new ArrayDeque<>(List.of(start));
        while (!queue.isEmpty()) {
            int curr = queue.removeFirst();
            for (int step : ADJACENT) {
                int pos = curr + step;
                if (!walls.contains(pos) && !occupied.contains(pos) && !distances.containsKey(pos)) {
                    distances.put(pos, distances.get(curr) + 1);
                    queue.addLast(pos);
                }
            }
        }
        return distances;
    }

    static boolean isAdjacent(int a, int b) {
        for (int step : ADJACENT) {
            if (a + step == b) return true;
        }
        return false;
    }

    static void move(Unit unit, List<Unit> enemies, Set<Integer> walls, Set<Integer> occupied) {
        for (Unit enemy : enemies) {
            if (isAdjacent(enemy.pos, unit.pos)) return;
        }

        Map<Integer, Integer> distances = distancesFrom(unit.pos, walls, occupied);

        // Nearest square, the first in reading order if tied
        int chosen = -1;
        for (Unit enemy : enemies) {
            for (int step : ADJACENT) {
                int pos = enemy.pos + step;
                if (walls.contains(pos) || occupied.contains(pos) || !distances.containsKey(pos)) continue;
                if (chosen < 0 || distances.get(pos) < distances.get(chosen)
                        || (distances.get(pos).equals(distances.get(chosen)) && pos < chosen)) {
                    chosen = pos;
                }
            }
        }
        if (chosen < 0) return;

        // The first step in reading order among those on a shortest path
        Map<Integer, Integer> back = distancesFrom(chosen, walls, occupied);
        int best = -1;
        for (int step : ADJACENT) {
            int pos = unit.pos + step;
            if (!back.containsKey(pos)) continue;
            if (best < 0 || back.get(pos) < back.get(best)) best = pos;
        }

        occupied.remove(unit.pos);
        occupied.add(best);
        unit.pos = best;
    }

    // Returns (outcome, 1 if any elf died)
    static int[] battle(int elfAttack) {
        Set<Integer> walls = new HashSet<>();
        List<Unit> units = new ArrayList<>();
        for (int r = 0; r < lines.size(); r++) {
            for (int c = 0; c < lines.get(r).length(); c++) {
                char cell = lines.get(r).charAt(c);
                int pos = r * WIDTH + c;
                if (cell == '#') walls.add(pos);
                if (cell == 'E') units.add(new Unit('E', pos, elfAttack));
                if (cell == 'G') units.add(new Unit('G', pos, 3));
            }
        }
        long numElves = units.stream().filter(unit -> unit.kind == 'E').count();

        int rounds = 0;
        while (true) {
            units.sort(Comparator.comparingInt(unit -> unit.pos));
            Set<Integer> occupied = new HashSet<>();
            for (Unit unit : units) occupied.add(unit.pos);

            for (Unit unit : units) {
                if (unit.hp <= 0) continue;

                List<Unit> enemies = new ArrayList<>();
                for (Unit other : units) {
                    if (other.kind != unit.kind && other.hp > 0) enemies.add(other);
                }
                if (enemies.isEmpty()) {
                    int hp = 0, elves = 0;
                    for (Unit other : units) {
                        if (other.hp > 0) {
                            hp += other.hp;
                            if (other.kind == 'E') elves++;
                        }
                    }
                    return new int[] {rounds * hp, elves < numElves ? 1 : 0};
                }

                move(unit, enemies, walls, occupied);

                Unit target = null;
                for (Unit enemy : enemies) {
                    if (!isAdjacent(enemy.pos, unit.pos)) continue;
                    if (target == null || enemy.hp < target.hp || (enemy.hp == target.hp && enemy.pos < target.pos)) target = enemy;
                }
                if (target != null) {
                    target.hp -= unit.attack;
                    if (target.hp <= 0) occupied.remove(target.pos);
                }
            }

            units.removeIf(unit -> unit.hp <= 0);
            rounds++;
        }
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        lines = readLines();

        int part1Res = battle(3)[0];

        // The lowest attack power that lets the elves win without losses
        int part2Res = 0;
        for (int elfAttack = 4;; elfAttack++) {
            int[] result = battle(elfAttack);
            if (result[1] == 0) {
                part2Res = result[0];
                break;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
