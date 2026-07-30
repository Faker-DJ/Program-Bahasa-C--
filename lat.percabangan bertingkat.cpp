#include <iostream>
using namespace std;
int main() {
    int angka1, angka2;
    cout << "Masukkan angka pertama: ";
    cin >> angka1;
    cout << "Masukkan angka kedua: ";
    cin >> angka2;

    if (angka1 > 0) {
        if (angka2 > 0) {
            cout << "Angka kedua positif." << endl;
        } else if (angka2 < 0) {
            cout << "Angka kedua negatif." << endl;
        } else {
            cout << "Angka kedua adalah nol." << endl;
        }
    } else if (angka1 < 0) {
        cout << "Angka pertama negatif." << endl;
    } else {
        cout << "Angka pertama adalah nol." << endl;
    }

cin.get();
}

