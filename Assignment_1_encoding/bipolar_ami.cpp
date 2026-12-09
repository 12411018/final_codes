#include <iostream>
using namespace std;

int main() {

    int arr[4] = {1, 0, 1, 0};
    int pulse = 1;

    cout << "Bipolar AMI Encoding" << endl;

    cout << "Input: ";
    for (int i = 0; i < 4; i++) {
        cout << arr[i] << "  ";
    }

    cout << endl << "Output: ";
    for (int i = 0; i < 4; i++) {
        if (arr[i] == 0) {
            cout << "0V  ";
        }
        else {
            if (pulse == 1) {
                cout << "+V  ";
            }
            else {
                cout << "-V  ";
            }
            pulse = -pulse;
        }
    }

    cout << endl;
    return 0;
}
