#include <iostream>
using namespace std;

int main() {

    int arr[4] = {1, 0, 1, 0};
    int level = -1;

    cout << "NRZ-I Encoding" << endl;

    cout << "Input: ";
    for (int i = 0; i < 4; i++) {
        cout << arr[i] << "  ";
    }

    cout << endl << "Output: ";
    for (int i = 0; i < 4; i++) {
        if (arr[i] == 1) {
            level = -level;
        }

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
