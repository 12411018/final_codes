
#include <iostream>
using namespace std;

int main() {

    int b[13] = {0};

    cout << "Enter 8 data bits: ";

    for (int i = 3; i <= 12; i++) {
        if (i == 4 || i == 8)
            continue;

        cin >> b[i];
    }

    // Calculate parity bits using XOR

    b[1] = b[3] ^ b[5] ^ b[7] ^ b[9] ^ b[11];

    b[2] = b[3] ^ b[6] ^ b[7] ^ b[10] ^ b[11];

    b[4] = b[5] ^ b[6] ^ b[7] ^ b[12];

    b[8] = b[9] ^ b[10] ^ b[11] ^ b[12];

    cout << "\nHamming Code: ";

    for (int i = 1; i <= 12; i++)
        cout << b[i];

    // Introduce error at position 5
    b[5] = b[5] ^ 1;

    cout << "\nReceived Code: ";

    for (int i = 1; i <= 12; i++)
        cout << b[i];

    // Calculate syndrome using XOR

    int s1 = b[1] ^ b[3] ^ b[5] ^ b[7] ^ b[9] ^ b[11];

    int s2 = b[2] ^ b[3] ^ b[6] ^ b[7] ^ b[10] ^ b[11];

    int s4 = b[4] ^ b[5] ^ b[6] ^ b[7] ^ b[12];

    int s8 = b[8] ^ b[9] ^ b[10] ^ b[11] ^ b[12];

    int error = s1 + (s2 * 2) + (s4 * 4) + (s8 * 8);

    cout << "\nError Position: " << error;

    if (error != 0) {
        b[error] = b[error] ^ 1;
        cout << "\nError Corrected!";
    }
    else {
        cout << "\nNo Error!";
    }

    cout << "\nCorrected Code: ";

    for (int i = 1; i <= 12; i++)
        cout << b[i];

    cout << endl;

    return 0;
}
