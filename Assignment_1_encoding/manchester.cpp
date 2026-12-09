#include <iostream>
using namespace std;

int main() {

    int arr[4] = {1, 0, 1, 0};

    cout << "Manchester Encoding (1: +V to -V, 0: -V to +V)" << endl;

    cout << "Input: ";
    for (int i = 0; i < 4; i++) {
        cout << arr[i] << "  ";
    }

    cout << endl << "Output (two half-bit levels): ";
    for (int i = 0; i < 4; i++) {
        if (arr[i] == 1) {
            cout << "+V -V  ";
        }
        else {
            cout << "-V +V  ";
        }
    }

    cout << endl;
    return 0;
}
