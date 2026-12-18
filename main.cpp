#include "graph.h"
#include <iostream>
#include <string>
using namespace std;

int bacaInt(const string& pesan, int minVal, int maxVal) {
    while (true) {
        cout << pesan;
        string s;
        getline(cin, s);
        try {
            size_t p;
            int n = stoi(s, &p);
            if (p == s.size() && n >= minVal && n <= maxVal) return n;
        } catch (...) {}
        cout << "Input tidak valid (" << minVal << " sampai " << maxVal << ").\n";
    }
}

string bacaKota(Graph &g, const string& pesan) {
    while (true) {
        cout << pesan;
        string nama;
        getline(cin, nama);
        if (cariVertex(g, nama) != nullptr) return nama;
        cout << "Kota tidak ditemukan. Coba lagi.\n";
    }
}

int main() {
    Graph g;
    buatGraph(g);

    int n = bacaInt("Jumlah kota (minimal 5): ", 5, 100);
    for (int i = 1; i <= n; ) {
        cout << "Kota ke-" << i << " : ";
        string nama;
        getline(cin, nama);
        if (nama.empty()) { cout << "Nama tidak boleh kosong.\n"; continue; }
        if (!tambahVertex(g, nama)) { cout << "Kota sudah ada.\n"; continue; }
        i++;
    }

    int maksJalur = n * (n - 1) / 2; // tiap pasang kota maksimal satu jalur
    int m = bacaInt("\nJumlah jalur: ", 1, maksJalur);
    for (int i = 1; i <= m; ) {
        cout << "\nJalur ke-" << i << endl;
        string a, b;
        cout << "Kota pertama : "; getline(cin, a);
        cout << "Kota kedua   : "; getline(cin, b);
        vertex* va = cariVertex(g, a);
        vertex* vb = cariVertex(g, b);
        if (va == nullptr || vb == nullptr) { cout << "Kota tidak ditemukan. Ulangi.\n"; continue; }
        if (va == vb) { cout << "Kota tidak boleh sama.\n"; continue; }
        if (adaJalur(va, vb)) { cout << "Jalur sudah ada.\n"; continue; }
        int jarak = bacaInt("Jarak (km)   : ", 1, 100000);
        tambahEdge(g, a, b, jarak);
        i++;
    }

    cout << "\n=== Graph ===\n";
    tampilGraph(g);

    char lagi;
    do {
        cout << endl;
        string asal   = bacaKota(g, "Asal kota                  : ");
        string tujuan = bacaKota(g, "Kota yang ingin dikunjungi : ");
        cout << endl;
        if (!adaJalur(cariVertex(g, asal), cariVertex(g, tujuan))) {
            cout << "Tidak ada jalur dari " << asal << " ke " << tujuan << ".\n";
            cout << "\nTambah jalur baru"<< endl;
            string a, b;
            cout << "Kota pertama : "; getline(cin, a);
            cout << "Kota kedua   : "; getline(cin, b);
            vertex* va = cariVertex(g, a);
            vertex* vb = cariVertex(g, b);
            if (va == nullptr || vb == nullptr) { cout << "Kota tidak ditemukan. Ulangi.\n"; continue; }
            if (va == vb) { cout << "Kota tidak boleh sama.\n"; continue; }
            if (adaJalur(va, vb)) { cout << "Jalur sudah ada.\n"; continue; }
            int jarak = bacaInt("Jarak (km)   : ", 1, 100000);
            tambahEdge(g, a, b, jarak);
        } 
        
        cariRute(g, asal, tujuan);

        cout << "\nCari rute lagi? (y/n): ";
        string s;
        getline(cin, s);
        lagi = s.empty() ? 'n' : s[0];
    } while (lagi == 'y' || lagi == 'Y');

    return 0;
}