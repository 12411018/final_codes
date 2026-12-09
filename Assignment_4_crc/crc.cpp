
#include <iostream>
#include <string>
using namespace std;

// Function to perform CRC division
string divide(string data, string generator) {

    int n = generator.length();

    for (int i = 0; i <= (int)data.length() - n; i++) {

        if (data[i] == '1') {

            for (int j = 0; j < n; j++) {

                if (data[i + j] == generator[j])
                    data[i + j] = '0';  
                else
                    data[i + j] = '1';
            }
        }
    }

    return data.substr(data.length() - n + 1);
}

int main() {

    string data, generator;

    cout << "Enter Data: ";
    cin >> data;

    cout << "Enter Generator: ";
    cin >> generator;

    // Step 1: Append zeros
    string appended = data + string(generator.length() - 1, '0');

    // Step 2: Calculate CRC remainder
    string crc = divide(appended, generator);

    // Step 3: Generate transmitted data
    string transmitted = data + crc;

    cout << "\nCRC Remainder: " << crc;
    cout << "\nTransmitted Data: " << transmitted;

    // Step 4: Receiver side
    string received;

    cout << "\n\nEnter Received Data: ";
    cin >> received;

    // Step 5: Check remainder
    string remainder = divide(received, generator);

    cout << "Receiver Remainder: " << remainder;

    if (remainder.find('1') == string::npos)
        cout << "\nNo Error Detected!";
    else
        cout << "\nError Detected!";

    return 0;
}
