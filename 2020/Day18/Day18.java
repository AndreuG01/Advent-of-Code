import java.nio.file.*;

public class Day18 {
    record Result(long value, int pos) {}

    // Evaluates from pos to the closing parenthesis.
    // Returns the value and the position after it.
    // With additionFirst, the sums are kept in value and multiplied at the end
    static Result evaluate(String tokens, int start, boolean additionFirst) {
        long product = 1;
        Result first = operand(tokens, start, additionFirst);
        long value = first.value();
        int pos = first.pos();
        while (pos < tokens.length() && tokens.charAt(pos) != ')') {
            Result right = operand(tokens, pos + 1, additionFirst);
            if (tokens.charAt(pos) == '+') {
                value += right.value();
            } else if (additionFirst) {
                product *= value;
                value = right.value();
            } else {
                value *= right.value();
            }
            pos = right.pos();
        }
        return new Result(product * value, pos);
    }

    static Result operand(String tokens, int pos, boolean additionFirst) {
        if (tokens.charAt(pos) == '(') {
            Result inner = evaluate(tokens, pos + 1, additionFirst);
            return new Result(inner.value(), inner.pos() + 1);  // skip the ")"
        }
        return new Result(tokens.charAt(pos) - '0', pos + 1);
    }

    public static void main(String[] args) throws Exception {
        long part1Res = 0;
        long part2Res = 0;

        for (String line : Files.readString(Path.of(args[0])).strip().split("\n")) {
            // All the numbers have one digit, so each character is a token
            String tokens = line.replace(" ", "");
            part1Res += evaluate(tokens, 0, false).value();
            part2Res += evaluate(tokens, 0, true).value();
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
