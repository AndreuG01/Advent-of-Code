import sys

# Not stripped: the spaces at the start of the lines are part of the map
file_content = open(sys.argv[1]).read().rstrip("\n")

part_1_res = 0
part_2_res = 0

grid = file_content.splitlines()

DIRECTIONS = {"^": (0, -1), ">": (1, 0), "v": (0, 1), "<": (-1, 0)}


class Cart:
    def __init__(self, x: int, y: int, dx: int, dy: int):
        self.x = x
        self.y = y
        self.dx = dx
        self.dy = dy
        self.turns = 0
        self.crashed = False

    def move(self):
        self.x += self.dx
        self.y += self.dy
        track = grid[self.y][self.x]
        if track == "/":
            self.dx, self.dy = -self.dy, -self.dx
        elif track == "\\":
            self.dx, self.dy = self.dy, self.dx
        elif track == "+":
            # Left, straight, right, and again
            if self.turns % 3 == 0:
                self.dx, self.dy = self.dy, -self.dx
            elif self.turns % 3 == 2:
                self.dx, self.dy = -self.dy, self.dx
            self.turns += 1


carts = []
for y, row in enumerate(grid):
    for x, cell in enumerate(row):
        if cell in DIRECTIONS:
            carts.append(Cart(x, y, *DIRECTIONS[cell]))

first_crash = None
while len(carts) > 1:
    # Carts move in reading order
    carts.sort(key=lambda cart: (cart.y, cart.x))
    for cart in carts:
        if cart.crashed:
            continue
        cart.move()
        for other in carts:
            if other is not cart and not other.crashed and (other.x, other.y) == (cart.x, cart.y):
                cart.crashed = True
                other.crashed = True
                if first_crash is None:
                    first_crash = f"{cart.x},{cart.y}"
    carts = [cart for cart in carts if not cart.crashed]

part_1_res = first_crash
part_2_res = f"{carts[0].x},{carts[0].y}"


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
