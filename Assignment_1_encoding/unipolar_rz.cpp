
#include <iostream>
using namespace std;

int main() {

    int arr[4] = {1, 0, 1, 0};

    cout << "Unipolar NRZ Encoding" << endl;

    cout << "Input: ";

    for (int i = 0; i < 4; i++) {
        cout << arr[i] << "  ";
    }

    cout << endl;

    cout << "Output: ";

    for (int i = 0; i < 4; i++) {

        if (arr[i] == 1) {
            cout << "+V  ";
        }
        else {
            cout << "0V  ";
        }
    }

    cout << endl;

    return 0;
}
