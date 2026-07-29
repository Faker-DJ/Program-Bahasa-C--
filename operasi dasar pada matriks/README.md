# Operasi Matriks Menggunakan C++

## Deskripsi

Program ini dibuat menggunakan bahasa pemrograman **C++** untuk melakukan beberapa operasi matriks berukuran **2×2**. Program menggunakan tiga buah matriks, yaitu A, B, dan C, kemudian menghitung hasil dari beberapa operasi dan menampilkannya di layar.

---

## Matriks yang Digunakan

### Matriks A

```
1 2
3 4
```

### Matriks B

```
5 6
7 8
```

### Matriks C

```
1 2
3 4
```

---

## Operasi yang Dilakukan

Program menghitung tiga operasi matriks, yaitu:

### 1. Penjumlahan dan Pengurangan Matriks

```
D = A + B - C
```

Operasi ini dilakukan dengan menjumlahkan setiap elemen matriks A dan B, kemudian mengurangi hasilnya dengan elemen matriks C yang memiliki posisi yang sama.

---

### 2. Perkalian dan Penjumlahan Matriks

```
D = (B × C) + A
```

Program terlebih dahulu menghitung hasil perkalian matriks B dan C menggunakan nested loop.

> **Catatan:** Pada kode yang ada sekarang, program hanya menghitung hasil **B × C** dan belum menambahkan matriks **A**. Jika ingin sesuai dengan judul operasi, perlu ditambahkan proses penjumlahan matriks A setelah perkalian selesai.

---

### 3. Pengurangan Matriks

```
D = C - (A × B)
```

Program menghitung hasil perkalian matriks A dan B, kemudian hasil tersebut dikurangi dari matriks C.

---

## Konsep yang Dipelajari

Program ini menggunakan beberapa konsep dasar C++, yaitu:

- Array dua dimensi
- Perulangan bersarang (Nested Loop)
- Penjumlahan matriks
- Pengurangan matriks
- Perkalian matriks
- Operasi aritmatika pada matriks

---

## Cara Menjalankan Program

### Menggunakan Code::Blocks

1. Buka file `main.cpp`.
2. Klik **Build and Run (F9)**.
3. Hasil operasi matriks akan muncul pada layar.

---

## Output Program

### Hasil A + B - C

```
5 6
7 8
```

### Hasil B × C

```
23 34
31 46
```

### Hasil C - (A × B)

```
-18 -20
-40 -46
```

---

## Kesimpulan

Program ini dibuat untuk mempelajari operasi dasar matriks menggunakan bahasa C++. Dari program ini kita dapat memahami cara menggunakan array dua dimensi, nested loop, serta cara melakukan penjumlahan, pengurangan, dan perkalian matriks.

---

## Penulis

**Nama:** (Dzikran F.)

**Mata Kuliah:** Algoritma dan Pemrograman