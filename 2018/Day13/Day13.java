import java.nio.file.*;
import java.util.*;

public class Day13 {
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

    static List<String> grid;

    static class Cart {
        int x, y, dx, dy;
        int turns = 0;
        boolean crashed = false;

        Cart(int x, int y, int dx, int dy) {
            this.x = x;
            this.y = y;
            this.dx = dx;
            this.dy = dy;
        }

        void move() {
            x += dx;
            y += dy;
            char track = grid.get(y).charAt(x);
            int oldDx = dx, oldDy = dy;
            if (track == '/') {
                dx = -oldDy;
                dy = -oldDx;
            } else if (track == '\\') {
                dx = oldDy;
                dy = oldDx;
            } else if (track == '+') {
                // Left, straight, right, and again
                if (turns % 3 == 0) {
                    dx = oldDy;
                    dy = -oldDx;
                } else if (turns % 3 == 2) {
                    dx = -oldDy;
                    dy = oldDx;
                }
                turns++;
            }
        }
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        // readText only trims the end: the spaces at the start are part of the map
        grid = readLines();

        List<Cart> carts = new ArrayList<>();
        for (int y = 0; y < grid.size(); y++) {
            for (int x = 0; x < grid.get(y).length(); x++) {
                char cell = grid.get(y).charAt(x);
                if (cell == '^') carts.add(new Cart(x, y, 0, -1));
                if (cell == '>') carts.add(new Cart(x, y, 1, 0));
                if (cell == 'v') carts.add(new Cart(x, y, 0, 1));
                if (cell == '<') carts.add(new Cart(x, y, -1, 0));
            }
        }

        String firstCrash = null;
        while (carts.size() > 1) {
            // Carts move in reading order
            carts.sort(Comparator.<Cart>comparingInt(cart -> cart.y).thenComparingInt(cart -> cart.x));
            for (Cart cart : carts) {
                if (cart.crashed) continue;
                cart.move();
                for (Cart other : carts) {
                    if (other != cart && !other.crashed && other.x == cart.x && other.y == cart.y) {
                        cart.crashed = true;
                        other.crashed = true;
                        if (firstCrash == null) firstCrash = cart.x + "," + cart.y;
                    }
                }
            }
            carts.removeIf(cart -> cart.crashed);
        }

        System.out.println("Part 1 res: " + firstCrash);
        System.out.println("Part 2 res: " + carts.get(0).x + "," + carts.get(0).y);
    }
}
