#include <iostream>
using namespace std;

class utama
{
    public:
        void insert();
        void baca();
        void pengurutan();
        void pencarian(int cari);
        void binarySearch(int cari);
        void sequentialSearch(int cari);

    utama(int n)
    {
        ukuran = n;
        arr = new int[ukuran];
    }

    ~utama()
    {
        delete[] arr;
    }

    int *arr;
    int ukuran;

    // Implementasi Radix Sort
    void radixSort();

    // Implementasi Counting Sort
    void countingSort();
};

void utama::insert()
{
    for (int i = 0; i < ukuran; i++)
    {
        cout << "Nilai ke " << (i + 1) << ": ";
        cin >> arr[i];
    }
}

void utama::baca()
{
    cout << "Baca isi array:" << endl;
    for(int i = 0; i < ukuran; i++)
    {
        cout << "Isi Array ke " << (i + 1) << ": " << arr[i] << endl;
    }
    cout << endl;
}


void utama::pengurutan()
{
    char n;
    cout << "Silakan Pilih Teknik Pengurutan yang diinginkan" << endl;
    cout << "1. Bubble Sort" << endl;
    cout << "2. Insertion Sort" << endl;
    cout << "3. Radix Sort" << endl;
    cout << "4. Counting Sort" << endl;
    cout << "Masukan Teknik Pengurutan yang diinginkan: ";
    cin >> n;

    switch(n)
    {
        case '1':
            // Implementasi Bubble Sort
            for (int i = 0; i < ukuran-1; i++) {
                for (int j = 0; j < ukuran-i-1; j++) {
                    if (arr[j] > arr[j+1]) {
                        // Tukar nilai
                        int temp = arr[j];
                        arr[j] = arr[j+1];
                        arr[j+1] = temp;
                    }
                }
            }
            break;
        case '2':
            // Implementasi Insertion Sort
            for (int i = 1; i < ukuran; i++) {
                int key = arr[i];
                int j = i - 1;
                while (j >= 0 && arr[j] > key) {
                    arr[j + 1] = arr[j];
                    j = j - 1;
                }
                arr[j + 1] = key;
            }
            break;
        case '3':
            // Implementasi Radix Sort
            radixSort();
            break;
        case '4':
            // Implementasi Counting Sort
            countingSort();
            break;
        default:
            cout << "Pilihan anda salah" << endl;

    }

}


void utama::pencarian(int cari)
{
    int hasil = 0, found = -1;
    cout << "Masukan Algoritma Pencarian yang anda inginkan:" << endl;
    cout << "1. Sequential Search" << endl;
    cout << "2. Binary Search" << endl;
    cout << "Pencarian: ";
    int n;
    cin >> n;

    if(n == 1)
    {
        sequentialSearch(cari);
        return;
    }
    else if (n == 2)
    {
        binarySearch(cari);
        return;
    }
    else
    {
        cout << "Angka yang anda masukkan salah" << endl;
    }
}

// Implementasi Radix Sort
void utama::radixSort() {
    // Temukan nilai maksimum dalam array
    int max = arr[0];
    for (int i = 1; i < ukuran; i++) {
        if (arr[i] > max)
            max = arr[i];
    }

    // Lakukan counting sort untuk setiap digit, mulai dari digit terkecil hingga terbesar
    for (int exp = 1; max / exp > 0; exp *= 10) {
        // Implementasi Counting Sort berdasarkan digit tertentu dalam Radix Sort
        int output[ukuran] = {0};
        int count[10] = {0};

        // Hitung jumlah kemunculan setiap digit
        for (int i = 0; i < ukuran; i++)
            count[(arr[i] / exp) % 10]++;

        // Ubah count[i] menjadi posisi aktual dalam output
        for (int i = 1; i < 10; i++)
            count[i] += count[i - 1];

        // Bangun output array
        for (int i = ukuran - 1; i >= 0; i--) {
            output[count[(arr[i] / exp) % 10] - 1] = arr[i];
            count[(arr[i] / exp) % 10]--;
        }

        // Salin output array ke array asli
        for (int i = 0; i < ukuran; i++)
            arr[i] = output[i];
    }
}

// Implementasi Counting Sort
void utama::countingSort() {
    // Temukan nilai maksimum dalam array
    int max = arr[0];
    for (int i = 1; i < ukuran; i++) {
        if (arr[i] > max)
            max = arr[i];
    }

    // Inisialisasi array counting
    int count[max + 1] = {0};

    // Hitung jumlah kemunculan setiap elemen
    for (int i = 0; i < ukuran; i++)
        count[arr[i]]++;

    // Bangun array output yang diurutkan
    int output[ukuran];
    int idx = 0;
    for (int i = 0; i <= max; i++) {
        while (count[i] > 0) {
            output[idx++] = i;
            count[i]--;
        }
    }

    // Salin array output ke array asli
    for (int i = 0; i < ukuran; i++)
        arr[i] = output[i];
}

// Implementasi Binary Search
void utama::binarySearch(int cari) {
    int awal = 0, akhir = ukuran - 1;
    while (awal <= akhir) {
        int tengah = (awal + akhir) / 2;
        if (arr[tengah] == cari) {
            cout << "Nilai " << cari << " ditemukan pada index ke " << (tengah + 1) << endl;
            return;
        }
        if (arr[tengah] < cari)
            awal = tengah + 1;
        else
            akhir = tengah - 1;
    }
    cout << "Angka tidak ditemukan" << endl;
}

// Implementasi Sequential Search
void utama::sequentialSearch(int cari) {
    for (int i = 0; i < ukuran; i++) {
        if (arr[i] == cari) {
            cout << "Nilai " << cari << " ditemukan pada index ke " << (i + 1) << endl;
            return;
        }
    }
    cout << "Angka tidak ditemukan" << endl;
}

int main()
{
    int ukuran, nilai;
    cout << "Program Pencarian dan Pengurutan :" << endl;
    cout << endl;
    cout << "Masukan Jumlah Array yang diinputkan :";
    cin >> ukuran;
    utama a(ukuran); // inisialisasi obyek a dari class utama
    a.insert();
    a.baca();
    a.pengurutan();
    a.baca();

    cout << "Apakah anda ingin melakukan pencarian" << endl;
    cout << "Jika iya, masukan angka, jika tidak, tekan -88:" << endl;
    cin >> nilai;

    if(nilai != -88)
    {
        a.pencarian(nilai);
    }
    else
    {
        cout << "Thanks and bye-bye" << endl;
    }


    return 0;
}
