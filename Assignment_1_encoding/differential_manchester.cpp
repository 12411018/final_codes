#include <iostream>
using namespace std;

int main() {

    int arr[4] = {1, 0, 1, 0};
    int level = 1;

    cout << "Differential Manchester Encoding (0: transition at start)" << endl;

    cout << "Input: ";
    for (int i = 0; i < 4; i++) {
        cout << arr[i] << "  ";
    }

    cout << endl << "Output (two half-bit levels): ";
    for (int i = 0; i < 4; i++) {
        if (arr[i] == 0) {
            level = -level;
        }

        if (level == 1) {
            cout << "+V ";
        }
        else {
            cout << "-V ";
        }

        level = -level;

        if (level == 1) {
            cout << "+V  ";
        }
        else {
            cout << "-V  ";
        }
    }

    cout << endl;
    return 0;
}
