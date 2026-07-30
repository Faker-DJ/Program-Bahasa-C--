#include <iostream>
using namespace std;

main()
{
    int nilai;
    int jumlahAngka = 0;        
    int totalPositif = 0; 
    int totalNegatif = 0; 

    do
    {
        cout << "Selama Angka -99 tidak ditekan maka permainan berjalan terus" << endl;
        cout << "Tekan -99 untuk keluar: ";
        cin >> nilai;
        cout << endl;

        if (nilai != -99)
        {
            jumlahAngka++;
            if (nilai > 0)
            {
                totalPositif++; 
            }
            else if (nilai < 0)
            {
                totalNegatif++; 
            }
        }
    }
    while (nilai != -99);
    
    cout << "Perulangan berhenti karena nilai yang diinputkan: " << nilai << endl;
    cout << "Jumlah total angka yang dimasukkan: " << jumlahAngka << endl;
    cout << "Jumlah angka positif yang dimasukkan: " << totalPositif << endl;
    cout << "Jumlah angka negatif yang dimasukkan: " << totalNegatif << endl;
}
