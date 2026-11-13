import java.util.*;

import java.io.*;

class Burrow {
    public String content;
    public int energy;

    public Burrow(String content, int energy) {
        this.content = content;
        this.energy = energy;
    }
}

public class Day23 {

    private static final int HALLWAY = 11;
    private static final int[] ROOM_COLUMNS = {2, 4, 6, 8};
    private static final int[] STEP_ENERGY = {1, 10, 100, 1000};

    static boolean hallwayClear(String burrow, int from, int to) {
        // from itself is not checked, as the amphipod moving can be there
        int step = from < to ? 1 : -1;
        for (int i = from + step; i != to + step; i += step) {
            if (burrow.charAt(i) != '.') {
                return false;
            }
        }
        return true;
    }

    static String swap(String burrow, int first, int second) {
        char[] chars = burrow.toCharArray();
        char temporary = chars[first];
        chars[first] = chars[second];
        chars[second] = temporary;
        return new String(chars);
    }

    // The burrow is the 11 hallway positions and then each room from top to bottom
    static List<Burrow> nextMoves(Burrow current, int depth) {
        List<Burrow> moves = new ArrayList<Burrow>();
        String burrow = current.content;

        // From the hallway into its room, only if the room has no strangers
        for (int position = 0; position < HALLWAY; position++) {
            char amphipod = burrow.charAt(position);
            if (amphipod == '.') {
                continue;
            }
            int room = amphipod - 'A';
            int roomStart = HALLWAY + room * depth;
            String roomContent = burrow.substring(roomStart, roomStart + depth);
            if (roomContent.replace(".", "").replace(String.valueOf(amphipod), "").length() > 0) {
                continue;
            }
            if (!hallwayClear(burrow, position, ROOM_COLUMNS[room])) {
                continue;
            }
            int spot = roomContent.lastIndexOf('.');
            int steps = Math.abs(position - ROOM_COLUMNS[room]) + spot + 1;
            moves.add(new Burrow(swap(burrow, position, roomStart + spot), current.energy + steps * STEP_ENERGY[room]));
        }

        // From the top of a room to the hallway, unless everybody there is already home
        for (int room = 0; room < 4; room++) {
            int roomStart = HALLWAY + room * depth;
            String roomContent = burrow.substring(roomStart, roomStart + depth);
            String occupants = roomContent.replace(".", "");
            if (occupants.replace(String.valueOf((char) ('A' + room)), "").length() == 0) {
                continue;
            }
            int top = depth - occupants.length();
            char amphipod = roomContent.charAt(top);
            for (int position = 0; position < HALLWAY; position++) {
                boolean aboveRoom = position == 2 || position == 4 || position == 6 || position == 8;
                if (aboveRoom || !hallwayClear(burrow, ROOM_COLUMNS[room], position) || burrow.charAt(ROOM_COLUMNS[room]) != '.') {
                    continue;
                }
                int steps = Math.abs(position - ROOM_COLUMNS[room]) + top + 1;
                moves.add(new Burrow(swap(burrow, roomStart + top, position), current.energy + steps * STEP_ENERGY[amphipod - 'A']));
            }
        }
        return moves;
    }

    // Dijkstra: always continue from the burrow that has spent the least energy so far
    static int leastEnergy(List<String> rows) {
        int depth = rows.size();
        String start = "...........";
        String goal = "...........";
        for (int room = 0; room < 4; room++) {
            for (String row : rows) {
                start += row.charAt(3 + 2 * room);
                goal += (char) ('A' + room);
            }
        }

        Map<String, Integer> bestEnergy = new HashMap<String, Integer>();
        PriorityQueue<Burrow> queue = new PriorityQueue<Burrow>(Comparator.comparingInt((Burrow burrow) -> burrow.energy));
        queue.add(new Burrow(start, 0));
        bestEnergy.put(start, 0);
        while (!queue.isEmpty()) {
            Burrow current = queue.poll();
            if (current.content.equals(goal)) {
                return current.energy;
            }
            if (current.energy > bestEnergy.get(current.content)) {
                continue;
            }
            for (Burrow next : nextMoves(current, depth)) {
                if (next.energy < bestEnergy.getOrDefault(next.content, Integer.MAX_VALUE)) {
                    bestEnergy.put(next.content, next.energy);
                    queue.add(next);
                }
            }
        }
        return -1;
    }

    static List<String> readRows(Scanner fileReader) {
        List<String> rows = new ArrayList<String>();
        while (fileReader.hasNext()) {
            String currentLine = fileReader.nextLine();
            if (currentLine.replaceAll("[^A-D]", "").length() == 4) {
                rows.add(currentLine);
            }
        }
        return rows;
    }

    static int partA(Scanner fileReader) {
        return leastEnergy(readRows(fileReader));
    }

    static int partB(Scanner fileReader) {
        // The two folded lines of the diagram go between the two rows of the input
        List<String> rows = readRows(fileReader);
        rows.add(1, "  #D#C#B#A#");
        rows.add(2, "  #D#B#A#C#");
        return leastEnergy(rows);
    }

    public static void main(String[] args) {
        try {
            Scanner fileReaderA = new Scanner(new File(args[0]));
            Scanner fileReaderB = new Scanner(new File(args[0]));

            System.out.println("Part 1 res: " + partA(fileReaderA));
            fileReaderA.close();
            System.out.println("Part 2 res: " + partB(fileReaderB));
            fileReaderB.close();

        } catch (FileNotFoundException e) {
            System.out.println("The file could not be found");
            e.printStackTrace();
        }
    }
}
