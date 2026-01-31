/*
 * Danawan Bimantoro
 */
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;

typedef struct {
  int kode;
  string nama;
  int harga;
  int stok;
} barang_t;

barang_t inventory[100];
int jumlah = 0;

#define MAX_STACK 10;

typedef struct {
  int kode;
  int jumlah;
  int total;
} transaksi_t;

typedef struct {
  int top;
  transaksi_t data[10];
} stack_t;

stack_t transaksi_stack;

void initTransaksi() { transaksi_stack.top = -1; }

/*
 * Function untuk menambahkan barang baru dengan mengisikan data berupa
 * kode = integer
 * nama = string
 * stok awal = integer
 * harga = integer
 * kemudian dilakukan penyimpanan ke dalam data array yang telah dinisialisasi
 * sebelumnya.
 */
void tambahBarang() {
  cout << "\n=== Tambah Barang Baru ===\n";
  cout << "Masukkan kode barang(integer) : ";
  cin >> inventory[jumlah].kode;
  cin.ignore();
  cout << "Masukkan nama barang          : ";
  getline(cin, inventory[jumlah].nama);
  cout << "Masukkan stok awal            : ";
  cin >> inventory[jumlah].stok;
  cout << "Masukkan harga                : ";
  cin >> inventory[jumlah].harga;

  jumlah++;
  cout << "Barang berhasil ditambahkan!\n";
}

/*
 * Menampilkan barang dengan mencetak melalui looping pada variabel invetory
 */
void showBarang() {
  cout << "\n=== Daftar Barang ===\n";
  cout << left << setw(10) << "Kode" << setw(20) << "Nama" << setw(12)
       << "Harga" << setw(8) << "Stok" << endl;

  cout << "------------------------------------------------------------\n";

  for (int i = 0; i < jumlah; i++) {
    cout << left << setw(10) << inventory[i].kode << setw(20)
         << inventory[i].nama << setw(12) << inventory[i].harga << setw(8)
         << inventory[i].stok << endl;
  }
}

/*
 * Function untuk pencarian barang dengan menggunakan input berupa nama barang
 * atau kode barang. Ketika barang ditemukan maka akan dilakukan cetak terhadap
 * barang tersebut. Apabila tidak ditemukan makan akan dicetak keterangan bahwa
 * barang tidak ditemukan
 */
void cariBarang() {
  string cari;
  bool ketemu = false;

  cout << "\nMasukkan nama atau kategori barang yang dicari: ";
  cin.ignore();
  getline(cin, cari);

  int intcari = stoi(cari);

  for (int i = 0; i < jumlah; i++) {
    if (inventory[i].nama == cari || inventory[i].kode == intcari) {
      cout << "\nBarang tersedia!\n";
      cout << "Kode     : " << inventory[i].kode << endl;
      cout << "Nama     : " << inventory[i].nama << endl;
      cout << "Harga    : " << inventory[i].harga << endl;
      cout << "Stok     : " << inventory[i].stok << endl;
      ketemu = true;
      break;
    }
  }
  if (!ketemu) {
    cout << "Barang tidak ditemukan.\n";
  }
}

/*
 * Function untuk pembelian barang dengan memasukan kode yang akan dibeli
 * Ketika kode ditemukan maka dapat dilakukan pembelia jika tidak maka tidak
 * bisa melakukan pembelian Apabila dilakukan pembelian maka transaksi akan
 * dilakukan selain itu stock barang yang dibeli juga akan dikurangi Maksimal
 * jumlah pembelian adalah sebanyak stock yang tersedia
 */
void beliBarang() {
  int cari;
  bool ketemu = false;

  cout << "\nMasukkan kode barang yang akan dibeli: ";
  cin >> cari;

  int harga;
  int curStok;
  int indexInventory;

  for (int i = 0; i < jumlah; i++) {
    if (inventory[i].kode == cari) {
      cout << "\nBarang ditemukan!\n";
      cout << "Kode     : " << inventory[i].kode << endl;
      cout << "Nama     : " << inventory[i].nama << endl;
      cout << "Harga    : " << inventory[i].harga << endl;
      cout << "Stok     : " << inventory[i].stok << endl;
      ketemu = true;
      harga = inventory[i].harga;
      curStok = inventory[i].stok;
      indexInventory = i;
      break;
    }
  }

  int jumlahBeli = 0;
  cout << "Masukkan jumlah pembelian: ";
  cin >> jumlahBeli;

  if (jumlahBeli > curStok) {
    cout << "Jumlah pembelian melebih stok yang tersedia\n";
  } else {
    transaksi_t trx = {
        .kode = cari,
        .jumlah = jumlahBeli,
        .total = jumlahBeli * harga,
    };
    inventory[indexInventory].stok -= jumlahBeli;
    transaksi_stack.top++;
    transaksi_stack.data[transaksi_stack.top] = trx;
    cout << "Jumlah Beli " << jumlahBeli << "\n";
    cout << "Jumlah Harga Rp" << trx.total << "\n";
    cout << "Transaksi Berhasil\n";
    cout << "Stack top" << transaksi_stack.top << "\n";
  }

  if (!ketemu) {
    cout << "Barang tidak ada / tidak dapat dibeli.\n";
  }
}

/*
 * Memperlihatkan riwwayat transaksi dengan menampilkan data berupa stack dan
 * dilakukan looping untuk print data tsb.
 */
void showRiwayatTransaksi() {
  cout << "\n=== Riwayat Transaksi ===\n";
  for (int i = 0; i < transaksi_stack.top + 1; i++) {
    cout << "Transaksi #" << i << "\n";
    cout << "  Kode :" << transaksi_stack.data[i].kode << "\n";
    cout << "  Jumlah :" << transaksi_stack.data[i].jumlah << "\n";
    cout << "  Total :" << transaksi_stack.data[i].total << "\n";
    cout << "\n";
  }
}

void cekStockMenipis() {
  cout << "\n=== Daftar Invetory/Barang yang stoknya menipis ===\n";
  for (int i = 0; i < jumlah; i++) {
    cout << "------------------------------------------------------------\n";
    if (inventory[i].stok >= 10) {
      cout << "Barang :" << inventory[i].nama << "Stok Ok" << "\n";
    } else if (inventory[i].stok >= 5) {
      cout << "Barang :" << inventory[i].nama << "Stok Ok" << "\n";
    } else {
      cout << "Barang :" << inventory[i].nama << "Stok Menipis" << "\n";
    }
    cout << "\n";
  }
}

#define MAX_QUEUE 10

typedef struct {
  int kode;
  int jumlah;
  string namaPembeli;
} antrian_t;

typedef struct {
  int front;
  int rear;
  int count;
  antrian_t data[MAX_QUEUE];
} queue_t;

queue_t antrian_pembelian;

void initQueue() {
  antrian_pembelian.front = 0;
  antrian_pembelian.rear = -1;
  antrian_pembelian.count = 0;
}

bool isQueueEmpty() { return (antrian_pembelian.count == 0); }

bool isQueueFull() { return (antrian_pembelian.count == MAX_QUEUE); }

/*
 * Function untuk memulai antrian pembelian dengan memasukan nama pembeli, kode
 * barang yang akan dibeli dan jumlah barang yang akan dibeli
 */
void enqueue() {
  if (isQueueFull()) {
    cout << "\nAntrian penuh! Tidak dapat menambah antrian baru.\n";
    return;
  }

  antrian_t newAntrian;

  cout << "\n=== Tambah Antrian Pembelian ===\n";
  cout << "Masukkan nama pembeli: ";
  cin.ignore();
  getline(cin, newAntrian.namaPembeli);

  cout << "Masukkan kode barang: ";
  cin >> newAntrian.kode;

  bool ketemu = false;
  for (int i = 0; i < jumlah; i++) {
    if (inventory[i].kode == newAntrian.kode) {
      cout << "Barang: " << inventory[i].nama << endl;
      cout << "Harga: Rp" << inventory[i].harga << endl;
      cout << "Stok tersedia: " << inventory[i].stok << endl;
      ketemu = true;
      break;
    }
  }

  if (!ketemu) {
    cout << "Barang dengan kode tersebut tidak ditemukan!\n";
    return;
  }

  cout << "Masukkan jumlah yang ingin dibeli: ";
  cin >> newAntrian.jumlah;

  antrian_pembelian.rear = (antrian_pembelian.rear + 1) % MAX_QUEUE;
  antrian_pembelian.data[antrian_pembelian.rear] = newAntrian;
  antrian_pembelian.count++;

  cout << "\nAntrian berhasil ditambahkan!\n";
  cout << "Posisi antrian: " << antrian_pembelian.count << endl;
}

/*
 * Melihat antrian pembelian berdasarkan daftar antrian yang telah diinput
 * sebelumnya
 */
void lihatAntrian() {
  if (isQueueEmpty()) {
    cout << "\nAntrian kosong!\n";
    return;
  }

  cout << "\n=== Daftar Antrian Pembelian ===\n";
  cout << left << setw(5) << "No" << setw(20) << "Nama Pembeli" << setw(10)
       << "Kode" << setw(10) << "Jumlah" << endl;
  cout << "------------------------------------------------\n";

  int idx = antrian_pembelian.front;
  for (int i = 0; i < antrian_pembelian.count; i++) {
    cout << left << setw(5) << (i + 1) << setw(20)
         << antrian_pembelian.data[idx].namaPembeli << setw(10)
         << antrian_pembelian.data[idx].kode << setw(10)
         << antrian_pembelian.data[idx].jumlah << endl;
    idx = (idx + 1) % MAX_QUEUE;
  }
}

/*
 * Memproses data pembelian berdasarkan atrian yang ada dengan sistem FIFO atau
 * siapa yang mengantri duluan dia yang akan mendapatkan barang duluan
 * Selanjutnya ketika barang diproses maka stok barang akan dikurangi dari
 * inventory
 */
void prosesAntrian() {
  if (isQueueEmpty()) {
    cout << "\nTidak ada antrian untuk diproses!\n";
    return;
  }

  // Ambil antrian pertama
  antrian_t current = antrian_pembelian.data[antrian_pembelian.front];

  cout << "\n=== Proses Antrian Pembelian ===\n";
  cout << "Nama Pembeli: " << current.namaPembeli << endl;
  cout << "Kode Barang: " << current.kode << endl;
  cout << "Jumlah: " << current.jumlah << endl;

  // Cari barang di inventory
  bool ketemu = false;
  int indexInventory;
  int harga;
  int curStok;

  for (int i = 0; i < jumlah; i++) {
    if (inventory[i].kode == current.kode) {
      cout << "\nBarang: " << inventory[i].nama << endl;
      cout << "Harga: Rp" << inventory[i].harga << endl;
      cout << "Stok tersedia: " << inventory[i].stok << endl;
      ketemu = true;
      indexInventory = i;
      harga = inventory[i].harga;
      curStok = inventory[i].stok;
      break;
    }
  }

  if (!ketemu) {
    cout << "\nBarang tidak ditemukan! Antrian dibatalkan.\n";
    // Hapus dari queue
    antrian_pembelian.front = (antrian_pembelian.front + 1) % MAX_QUEUE;
    antrian_pembelian.count--;
    return;
  }

  // Cek stok
  if (current.jumlah > curStok) {
    cout << "\nStok tidak mencukupi! Antrian dibatalkan.\n";
    // Hapus dari queue
    antrian_pembelian.front = (antrian_pembelian.front + 1) % MAX_QUEUE;
    antrian_pembelian.count--;
    return;
  }

  // Proses transaksi
  int total = current.jumlah * harga;
  cout << "\nTotal Harga: Rp" << total << endl;

  // Update stok
  inventory[indexInventory].stok -= current.jumlah;

  // Simpan ke stack transaksi
  transaksi_t trx = {
      .kode = current.kode, .jumlah = current.jumlah, .total = total};
  transaksi_stack.top++;
  transaksi_stack.data[transaksi_stack.top] = trx;

  // Hapus dari queue
  antrian_pembelian.front = (antrian_pembelian.front + 1) % MAX_QUEUE;
  antrian_pembelian.count--;

  cout << "\n✓ Transaksi berhasil diproses!\n";
  cout << "Sisa antrian: " << antrian_pembelian.count << endl;
}
int main() {
  int menu;
  initTransaksi();
  initQueue();

  do {
    cout << "\n=== SISTEM INVENTARIS TOKOKU ===\n";
    cout << "1. Tambah Barang Baru\n";
    cout << "2. Lihat semua barang\n";
    cout << "3. Cari Barang(berdasarkan kode/nama)\n";
    cout << "4. Beli Barang(transaksi)\n";
    cout << "5. Lihat Riwayat Transaksi\n";
    cout << "6. Tambah Antrian Pembelian\n";
    cout << "7. Lihat Antrian Pembelian\n";
    cout << "8. Proses Antrian Pembelian\n";
    cout << "9. Cek Stok Menipis\n";
    cout << "10. Keluar\n";
    cout << "Pilih Menu: ";
    cin >> menu;

    switch (menu) {
    case 1:
      tambahBarang();
      break;
    case 2:
      showBarang();
      break;
    case 3:
      cariBarang();
      break;
    case 4:
      beliBarang();
      break;
    case 5:
      showRiwayatTransaksi();
      break;
    case 6:
      // mulai antrian
      enqueue();
      break;
    case 7:
      lihatAntrian();
      break;
    case 8:
      prosesAntrian();
      break;
    case 9:
      cekStockMenipis();
      break;
    case 10:
      cout << "Terima kasih!\n";
      break;
    default:
      cout << "Menu tidak valid!\n";
    }
  } while (menu != 10);

  return 0;
}
