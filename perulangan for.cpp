#include <iostream>
using namespace std;

main() {
    int batas, i, total_iterasi = 0; 
    cout << "Masukkan batas perulangan: ";
    cin >> batas;
    cout << endl;

    for(i = 1; i <= batas; i++) {
        if(i % 2 != 0) { 
            cout << "nilai i = " << i << endl;
            total_iterasi++; 
        }
    }

    cout << "Looping berhenti karena nilai i = " << i << endl;
    cout << "tersebut melebihi batas perulangan" << endl;
    cout << "Jumlah total literasi (perulangan yang terjadi): " << total_iterasi << endl;

    cin.get();
    
}
