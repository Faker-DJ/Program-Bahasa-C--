#include <iostream>
using namespace std;

string bubbleSort(string nim){
	int length = nim.length();

	for(int i = 0; i < length-1; i ++){
		for(int j = 0; j < length-i-1; j ++){
			if(nim[j] > nim[j+1]){
				int key = nim[j];
				nim[j] = nim[j+1];
				nim[j+1] = key;
			}
		}
	}
	return nim;
}

string insertionSort(string nim){
	int length = nim.length();

	for (int i = 1; i < length; i++) {
        int key = nim[i];
        int j = i - 1;
        while (j >= 0 && nim[j] > key) {
            nim[j + 1] = nim[j];
            j = j - 1;
        }
        nim[j + 1] = key;
    }
	return nim;
}

string radixSort(string nim){
	int max = nim[0];
	int length = nim.length();

    for (int i = 1; i < length; i++) {
        if (nim[i] > max)
            max = nim[i];
    }

    for (int exp = 1; max / exp > 0; exp *= 10) {
        int output[length] = {0};
        int count[10] = {0};

        for (int i = 0; i < length; i++)
            count[(nim[i] / exp) % 10]++;

        for (int i = 1; i < 10; i++)
            count[i] += count[i - 1];

        for (int i = length - 1; i >= 0; i--) {
            output[count[(nim[i] / exp) % 10] - 1] = nim[i];
            count[(nim[i] / exp) % 10]--;
        }

        for (int i = 0; i < length; i++)
            nim[i] = output[i];
    }
    return nim;
}

int main(){

	cout<<"Nama\t: Dzikran F.\n";
	cout<<"Prodi\t: Informatika\n";
	cout<<"========================\n\n";

	string nim;
	char pilihan;
	do{
	cout<<"Masukkan NIM anda: ";
	cin>>nim;
	int cari;
    cout << "Masukkan nilai yang ingin dicari: ";
    cin >> cari;

	int length = nim.length();

	cout<<"\nSoal 1 | Bubble sort\n";
	cout<<"Hasil = "<<bubbleSort(nim)<<endl;

	cout<<"\nSoal 2 | Insertion sort\n";
	cout<<"Hasil = "<<insertionSort(nim)<<endl;

	cout<<"\nSoal 3 | Radix sort\n";
	cout<<"Hasil = "<<radixSort(nim)<<endl;

	string hasilSort = bubbleSort(nim);
	int arr[length];
	for(int i = 0; i < length; i ++){
		arr[i] = hasilSort[i] - 48;
	}

	cout<<"\nArray = ";
	for(int i = 0; i < length; i++){
		cout<<arr[i]<< " ";
	}

	cout<<"\nSoal 4 | Sequential search\n";
	for (int i = 0; i < length; i++) {
        if (arr[i] == cari) {
            cout << "Nilai " << cari << " ditemukan pada index ke " << (i + 1) << endl;
        }
    }

    cout<<"\nSoal 5 | Sequential search\n";
	int awal = 0, akhir = length - 1;
    while (awal <= akhir) {
        int tengah = (awal + akhir) / 2;
        if (arr[tengah] == cari) {
            cout << "Nilai " << cari << " ditemukan pada index ke " << (tengah + 1) << endl;
          	break;
        }
        if (arr[tengah] < cari)
            awal = tengah + 1;
        else
            akhir = tengah - 1;
    }
	cout << "\nApa anda ingin melakukan perulangan? (y/t): ";
         cin >> pilihan;


       if (pilihan != 'y' && pilihan != 'Y') {
            break;
        }

        cout << endl;

    } while (true);
   cout << "\nTerima kasih telah menggunakan program ini.\n";
	return 0;
}
