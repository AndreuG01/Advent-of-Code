import java.nio.file.*;
import java.util.*;

public class Day25 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static long[] parseProgram(String text) {
        return Arrays.stream(text.split(",")).mapToLong(Long::parseLong).toArray();
    }

    static class Intcode {
        long[] memory;
        long ip = 0;
        long base = 0;
        ArrayDeque<Long> inputs = new ArrayDeque<>();
        List<Long> outputs = new ArrayList<>();
        boolean halted = false;

        Intcode(long[] program) {
            memory = program.clone();
        }

        long get(long address) {
            return address < memory.length ? memory[(int) address] : 0;
        }

        void set(long address, long value) {
            if (address >= memory.length) memory = Arrays.copyOf(memory, (int) address + 1);
            memory[(int) address] = value;
        }

        long address(int offset) {
            // The digits above the opcode give the mode of each parameter
            long[] powers = {1, 10, 100, 1000, 10000};
            long mode = get(ip) / powers[offset + 1] % 10;
            if (mode == 0) return get(ip + offset);
            if (mode == 1) return ip + offset;
            return base + get(ip + offset);
        }

        long lastOutput() {
            return outputs.get(outputs.size() - 1);
        }

        void run() {
            // Runs until the program halts, or until it needs an input it doesn't have
            while (true) {
                long opcode = get(ip) % 100;
                if (opcode == 99) {
                    halted = true;
                    return;
                }
                if (opcode == 3 && inputs.isEmpty()) return;
                if (opcode == 1 || opcode == 2 || opcode == 7 || opcode == 8) {
                    long a = get(address(1));
                    long b = get(address(2));
                    long value;
                    if (opcode == 1) value = a + b;
                    else if (opcode == 2) value = a * b;
                    else if (opcode == 7) value = a < b ? 1 : 0;
                    else value = a == b ? 1 : 0;
                    set(address(3), value);
                    ip += 4;
                } else if (opcode == 3) {
                    set(address(1), inputs.pollFirst());
                    ip += 2;
                } else if (opcode == 4) {
                    outputs.add(get(address(1)));
                    ip += 2;
                } else if (opcode == 5 || opcode == 6) {
                    boolean condition = get(address(1)) != 0;
                    if (condition == (opcode == 5)) ip = get(address(2));
                    else ip += 3;
                } else if (opcode == 9) {
                    base += get(address(1));
                    ip += 2;
                }
            }
        }
    }

    // Taking any of these ends the game
    static final Set<String> DANGEROUS = Set.of("infinite loop", "molten lava", "photons", "giant electromagnet", "escape pod");
    static final Map<String, String> OPPOSITE = Map.of("north", "south", "south", "north", "east", "west", "west", "east");

    record Room(String name, List<String> doors, List<String> items) {}

    static Intcode droid;
    static Set<String> visited = new HashSet<>();
    static List<String> carried = new ArrayList<>();
    static List<String> checkpointPath = new ArrayList<>();
    static String floorDirection = "";

    static String send(String command) {
        if (!command.isEmpty()) (command + "\n").chars().forEach(c -> droid.inputs.add((long) c));
        droid.run();
        StringBuilder text = new StringBuilder();
        for (long value : droid.outputs) text.append((char) value);
        droid.outputs.clear();
        return text.toString();
    }

    static Room parseRoom(String text) {
        String name = "";
        List<String> doors = new ArrayList<>();
        List<String> items = new ArrayList<>();
        List<String> section = doors;
        for (String line : text.lines().toList()) {
            if (line.startsWith("== ")) name = line.substring(3, line.length() - 3);
            else if (line.equals("Doors here lead:")) section = doors;
            else if (line.equals("Items here:")) section = items;
            else if (line.startsWith("- ")) section.add(line.substring(2));
        }
        return new Room(name, doors, items);
    }

    static void explore(String text, List<String> path) {
        // Walks every room picking up everything safe, and comes back
        Room room = parseRoom(text);
        visited.add(room.name);
        for (String item : room.items) {
            if (!DANGEROUS.contains(item)) {
                send("take " + item);
                carried.add(item);
            }
        }
        String back = path.isEmpty() ? "" : OPPOSITE.get(path.get(path.size() - 1));
        if (room.name.equals("Security Checkpoint")) {
            // The only door that isn't the way back goes to the floor that weighs us
            checkpointPath = path;
            for (String door : room.doors) {
                if (!door.equals(back)) floorDirection = door;
            }
            return;
        }
        for (String door : room.doors) {
            if (door.equals(back)) continue;
            String nextRoom = send(door);
            if (!visited.contains(parseRoom(nextRoom).name)) {
                List<String> nextPath = new ArrayList<>(path);
                nextPath.add(door);
                explore(nextRoom, nextPath);
            }
            send(OPPOSITE.get(door));
        }
    }

    public static void main(String[] args) throws Exception {
        droid = new Intcode(parseProgram(readText(args[0])));

        explore(send(""), new ArrayList<>());
        for (String direction : checkpointPath) send(direction);

        // Try every combination of items on the floor
        for (String item : carried) send("drop " + item);
        String part1Res = "0";
        int holding = 0;
        for (int combination = 0; combination < (1 << carried.size()); combination++) {
            for (int i = 0; i < carried.size(); i++) {
                boolean wanted = (combination >> i & 1) == 1;
                boolean held = (holding >> i & 1) == 1;
                if (held && !wanted) send("drop " + carried.get(i));
                if (wanted && !held) send("take " + carried.get(i));
            }
            holding = combination;
            String text = send(floorDirection);
            int found = text.indexOf("typing ");
            if (found >= 0) {
                part1Res = text.substring(found + 7).split(" ")[0];
                break;
            }
        }

        // Part 2 has no puzzle: its star only needs the other 49 stars
        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: Merry Christmas");
    }
}
