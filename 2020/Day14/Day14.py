import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

memory = {}
mask = ""
for line in file_content.splitlines():
    left, right = line.split(" = ")
    if left == "mask":
        mask = right
    else:
        address = int(left[4:-1])
        # The 1s of the mask set bits, the 0s clear them
        ones = int(mask.replace("X", "0"), 2)
        keep = int(mask.replace("X", "1"), 2)
        memory[address] = (int(right) | ones) & keep
part_1_res = sum(memory.values())


def floating_addresses(address: int, mask: str) -> list:
    # The 1s of the mask set bits and each X doubles the addresses
    addresses = [address | int(mask.replace("X", "0"), 2)]
    for i, char in enumerate(mask):
        if char == "X":
            bit = 1 << (len(mask) - 1 - i)
            addresses = [val & ~bit for val in addresses] + [val | bit for val in addresses]
    return addresses


# Part 2: the mask now changes where the values go
memory = {}
for line in file_content.splitlines():
    left, right = line.split(" = ")
    if left == "mask":
        mask = right
    else:
        for address in floating_addresses(int(left[4:-1]), mask):
            memory[address] = int(right)
part_2_res = sum(memory.values())


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
