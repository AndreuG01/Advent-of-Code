import java.nio.file.*;
import java.util.*;

public class Day22 {
    record Result(int winner, List<Integer> deck) {}

    static long score(List<Integer> deck) {
        long res = 0;
        for (int i = 0; i < deck.size(); i++) res += (long) (deck.size() - i) * deck.get(i);
        return res;
    }

    // Returns the winner and their deck
    static Result recursiveCombat(List<Integer> start1, List<Integer> start2) {
        LinkedList<Integer> deck1 = new LinkedList<>(start1);
        LinkedList<Integer> deck2 = new LinkedList<>(start2);
        Set<List<List<Integer>>> seen = new HashSet<>();
        while (!deck1.isEmpty() && !deck2.isEmpty()) {
            if (!seen.add(List.of(new ArrayList<>(deck1), new ArrayList<>(deck2)))) return new Result(1, deck1);

            int card1 = deck1.removeFirst();
            int card2 = deck2.removeFirst();

            int winner = card1 > card2 ? 1 : 2;
            if (deck1.size() >= card1 && deck2.size() >= card2) {
                winner = recursiveCombat(deck1.subList(0, card1), deck2.subList(0, card2)).winner();
            }

            if (winner == 1) {
                deck1.addAll(List.of(card1, card2));
            } else {
                deck2.addAll(List.of(card2, card1));
            }
        }
        return deck1.isEmpty() ? new Result(2, deck2) : new Result(1, deck1);
    }

    static List<Integer> parseDeck(String block) {
        List<Integer> deck = new ArrayList<>();
        String[] lines = block.split("\n");
        for (int i = 1; i < lines.length; i++) deck.add(Integer.parseInt(lines[i]));
        return deck;
    }

    public static void main(String[] args) throws Exception {
        String[] blocks = Files.readString(Path.of(args[0])).strip().split("\n\n");
        List<Integer> player1 = parseDeck(blocks[0]);
        List<Integer> player2 = parseDeck(blocks[1]);

        LinkedList<Integer> deck1 = new LinkedList<>(player1);
        LinkedList<Integer> deck2 = new LinkedList<>(player2);
        while (!deck1.isEmpty() && !deck2.isEmpty()) {
            int card1 = deck1.removeFirst();
            int card2 = deck2.removeFirst();
            if (card1 > card2) {
                deck1.addAll(List.of(card1, card2));
            } else {
                deck2.addAll(List.of(card2, card1));
            }
        }
        long part1Res = score(deck1.isEmpty() ? deck2 : deck1);
        long part2Res = score(recursiveCombat(player1, player2).deck());

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
