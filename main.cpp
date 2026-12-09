#include "graph.h"
#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

int main() {
	Graph g;
	buatGraph(g);

	// Daftar daerah pada contoh.
	tambahVertex(g, "Bandung");
	tambahVertex(g, "Cimahi");
	tambahVertex(g, "Garut");
	tambahVertex(g, "Subang");
	tambahVertex(g, "Cianjur");
	tambahVertex(g, "Pulau"); // Daerah uji yang tidak memiliki jalur

	tambahEdge(g, "Bandung", "Cimahi", 15);
	tambahEdge(g, "Bandung", "Garut", 60);
	tambahEdge(g, "Bandung", "Subang", 50);
	tambahEdge(g, "Cimahi", "Cianjur", 70);
	tambahEdge(g, "Garut", "Cianjur", 90);
	tambahEdge(g, "Subang", "Cimahi", 45);
	tambahEdge(g, "Pulau", "Subang", 20);

	const string namaKota[] = {
		"Bandung", "Cimahi", "Garut", "Subang", "Cianjur", "Pulau"
	};
	const int jumlahKota = sizeof(namaKota) / sizeof(namaKota[0]);

	auto pilihKota = [&](const string& label) {
		while (true) {
			cout << "\nPilih kota " << label << ":\n";
			for (int i = 0; i < jumlahKota; ++i) {
				cout << i + 1 << ". " << namaKota[i] << '\n';
			}
			cout << "Masukkan nomor atau nama kota " << label << ": ";

			string input;
			getline(cin, input);
			string kota = input;

			try {
				size_t posisiAkhir;
				int nomor = stoi(input, &posisiAkhir);
				if (posisiAkhir == input.length() && nomor >= 1 && nomor <= jumlahKota) {
					kota = namaKota[nomor - 1];
				}
			} catch (const invalid_argument&) {
				// Input bukan angka; periksa sebagai nama kota.
			} catch (const out_of_range&) {
				// Input angka di luar jangkauan; validasi di bawah akan menolaknya.
			}

			if (cariVertex(g, kota) != nullptr) {
				return kota;
			}

			cout << "Kota tidak ditemukan. Silakan input ulang dengan nomor atau nama kota yang tersedia.\n";
		}
	};

	string asal = pilihKota("asal");
	string tujuan = pilihKota("tujuan");

	cout << endl;
	cariRute(g, asal, tujuan);
	return 0;
}   