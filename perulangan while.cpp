#include <iostream>
using namespace std;

int main() {
    int nilai; 

    while (true) { 
        cout << "Masukkan nilai : ";
        cin >> nilai; 
        cout << endl;

        if (nilai == 0) { 
            break; 
        }

         
        while (nilai > 0) {
            cout << "Perulangan: " << nilai << endl; 
            nilai--; 
        }
    }

    cout << "Program berhenti karena nilai yang diinputkan adalah 0." << endl;
    return 0;
}

