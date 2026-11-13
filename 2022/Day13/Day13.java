import java.nio.file.*;
import java.util.*;

public class Day13 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static String text;
    static int i;

    // A packet is an Integer or a List of packets
    static Object parse() {
        if (text.charAt(i) == '[') {
            List<Object> items = new ArrayList<>();
            i += 1;
            while (text.charAt(i) != ']') {
                if (text.charAt(i) == ',') i += 1;
                else items.add(parse());
            }
            i += 1;
            return items;
        }
        int number = 0;
        while (Character.isDigit(text.charAt(i))) {
            number = number * 10 + (text.charAt(i) - '0');
            i += 1;
        }
        return number;
    }

    static Object parseLine(String line) {
        text = line;
        i = 0;
        return parse();
    }

    // Negative if a goes first, positive if b goes first, 0 if they are the same
    @SuppressWarnings("unchecked")
    static int compare(Object a, Object b) {
        if (a instanceof Integer && b instanceof Integer) return (Integer) a - (Integer) b;
        if (a instanceof Integer) return compare(List.of(a), b);
        if (b instanceof Integer) return compare(a, List.of(b));
        List<Object> first = (List<Object>) a;
        List<Object> second = (List<Object>) b;
        for (int idx = 0; idx < first.size() && idx < second.size(); idx++) {
            int res = compare(first.get(idx), second.get(idx));
            if (res != 0) return res;
        }
        return first.size() - second.size();
    }

    public static void main(String[] args) throws Exception {
        List<Object> packets = new ArrayList<>();
        for (String line : readLines(args[0])) {
            if (!line.isEmpty()) packets.add(parseLine(line));
        }

        int part1Res = 0;
        for (int idx = 0; idx + 1 < packets.size(); idx += 2) {
            if (compare(packets.get(idx), packets.get(idx + 1)) < 0) part1Res += idx / 2 + 1;
        }

        // No need to sort: a divider's position is how many packets go before it
        Object divider1 = parseLine("[[2]]");
        Object divider2 = parseLine("[[6]]");
        int position1 = 1, position2 = 2;
        for (Object packet : packets) {
            if (compare(packet, divider1) < 0) position1 += 1;
            if (compare(packet, divider2) < 0) position2 += 1;
        }
        int part2Res = position1 * position2;

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
