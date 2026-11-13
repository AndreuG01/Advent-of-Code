#include <fstream>
#include <iostream>

using namespace std;

const long long MODULUS = 20201227;

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    long long card_key, door_key;
    file >> card_key >> door_key;

    // The card's loop size is how many times 7 has to be transformed to get its key.
    // The door's key is transformed at the same time, so it ends as the encryption key
    long long value = 1;
    long long part_1_res = 1;
    while (value != card_key) {
        value = value * 7 % MODULUS;
        part_1_res = part_1_res * door_key % MODULUS;
    }
    int part_2_res = 0;

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
