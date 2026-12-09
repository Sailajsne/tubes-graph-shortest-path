#include "graph.h"
#include <iostream>
#include <vector>
using namespace std;

void cetakSemuaRute(vertex* sekarang, vertex* tujuan,
                    vector<vertex*>& jalur, int jarak, int& jumlahRute) {
    jalur.push_back(sekarang);

    if (sekarang == tujuan) {
        ++jumlahRute;
        cout << jumlahRute << ". ";
        for (size_t i = 0; i < jalur.size(); ++i) {
            cout << jalur[i]->nama;
            if (i + 1 < jalur.size()) {
                cout << " -> ";
            }
        }
        cout << " (" << jarak << " km)" << endl;
    } else {
        edge* currentEdge = sekarang->edges;
        while (currentEdge != nullptr) {
            bool sudahDilewati = false;
            for (vertex* kota : jalur) {
                if (kota == currentEdge->tujuan) {
                    sudahDilewati = true;
                    break;
                }
            }

            // Hindari mengulang kota agar pencarian rute tidak berputar dalam siklus.
            if (!sudahDilewati) {
                cetakSemuaRute(currentEdge->tujuan, tujuan, jalur,
                               jarak + currentEdge->bobot, jumlahRute);
            }
            currentEdge = currentEdge->next;
        }
    }

    jalur.pop_back();
}

void buatGraph(Graph &g) {
    g.head = nullptr; // Inisialisasi graph kosong
}

vertex* cariVertex(Graph &g, string nama) {
    vertex* current = g.head;
    while (current != nullptr) {
        if (current->nama == nama) {
            return current; // Daerah ditemukan
        }
        current = current->next;
    }
    return nullptr; // Daerah tidak ditemukan
}

bool tambahVertex(Graph &g, string nama) {
    if (cariVertex(g, nama) != nullptr) {
        return false; // Daerah sudah ada
    }
    vertex* newVertex = new vertex;
    newVertex->nama = nama;
    newVertex->edges = nullptr;
    newVertex->next = g.head;
    newVertex->jarak = Limit;
    newVertex->prev = nullptr;
    newVertex->dikunjungi = false;
    g.head = newVertex; // Tambahkan vertex baru di awal daftar
    return true; // Berhasil menambah daerah
}

bool tambahEdge(Graph &g, string asal, string tujuan, int bobot) {
    vertex* vAsal = cariVertex(g, asal);
    vertex* vTujuan = cariVertex(g, tujuan);
    if (vAsal == nullptr || vTujuan == nullptr) {
        return false; // Salah satu daerah tidak ditemukan
    }
    // Tambahkan edge dari asal ke tujuan
    edge* newEdge = new edge;
    newEdge->tujuan = vTujuan;
    newEdge->bobot = bobot;
    newEdge->next = vAsal->edges;
    vAsal->edges = newEdge;

    // Tambahkan edge dari tujuan ke asal (jalur dua arah)
    edge* newEdgeReverse = new edge;
    newEdgeReverse->tujuan = vAsal;
    newEdgeReverse->bobot = bobot;
    newEdgeReverse->next = vTujuan->edges;
    vTujuan->edges = newEdgeReverse;

    return true; // Berhasil menambah jalur
}

void tampilGraph(Graph &g) {
    vertex* current = g.head;
    while (current != nullptr) {
        cout << "Daerah: " << current->nama << endl;
        edge* currentEdge = current->edges;
        while (currentEdge != nullptr) {
            cout << "  -> Tujuan: " << currentEdge->tujuan->nama << ", Bobot: " << currentEdge->bobot << endl;
            currentEdge = currentEdge->next;
        }
        current = current->next;
    }
}

void cariRute(Graph &g, string asal, string tujuan) {
    vertex* startVertex = cariVertex(g, asal);
    vertex* endVertex = cariVertex(g, tujuan);
    if (startVertex == nullptr) {
        cout << "Daerah asal tidak ditemukan." << endl;
        return;
    }
    if (endVertex == nullptr) {
        cout << "Daerah tujuan tidak ditemukan." << endl;
        return;
    }

    // Tampilkan semua rute sederhana sebagai kandidat sebelum hasil Dijkstra.
    cout << "Semua kemungkinan rute dari " << asal << " ke " << tujuan << ":" << endl;
    vector<vertex*> jalur;
    int jumlahRute = 0;
    cetakSemuaRute(startVertex, endVertex, jalur, 0, jumlahRute);
    if (jumlahRute == 0) {
        cout << "Tidak ada rute yang dapat ditempuh." << endl;
    }

    // Implementasi algoritma Dijkstra untuk mencari rute terpendek.
    // Inisialisasi semua vertex
    vertex* current = g.head;
    while (current != nullptr) {
        current->jarak = Limit;
        current->prev = nullptr;
        current->dikunjungi = false;
        current = current->next;
    }

    startVertex->jarak = 0;

    // Proses Dijkstra
    while (true) {
        vertex* minVertex = nullptr;
        int minDistance = Limit;

        // Cari vertex dengan jarak minimum yang belum dikunjungi
        current = g.head;
        while (current != nullptr) {
            if (!current->dikunjungi && current->jarak < minDistance) {
                minDistance = current->jarak;
                minVertex = current;
            }
            current = current->next;
        }

        if (minVertex == nullptr) {
            break; // Semua vertex telah dikunjungi atau tidak ada yang dapat dijangkau
        }

        minVertex->dikunjungi = true;

        // Update jarak untuk semua tetangga dari minVertex
        edge* currentEdge = minVertex->edges;
        while (currentEdge != nullptr) {
            vertex* neighbor = currentEdge->tujuan;
            if (!neighbor->dikunjungi) {
                int newDistance = minVertex->jarak + currentEdge->bobot;
                if (newDistance < neighbor->jarak) {
                    neighbor->jarak = newDistance;
                    neighbor->prev = minVertex;
                }
            }
            currentEdge = currentEdge->next;
        }
    }

    // Cetak rute terpendek dari asal ke tujuan
    if (endVertex->jarak == Limit) {
        cout << "Tidak ada rute dari " << asal << " ke " << tujuan << "." << endl;
        return;
    }

    vector<string> rute;
    vertex* pathVertex = endVertex;
    while (pathVertex != nullptr) {
        rute.push_back(pathVertex->nama);
        pathVertex = pathVertex->prev;
    }

    cout << "Rute terpendek dari " << asal << " ke " << tujuan << ": ";
    for (int i = static_cast<int>(rute.size()) - 1; i >= 0; --i) {
        cout << rute[i];
        if (i > 0) {
            cout << " -> ";
        }
    }
    cout << endl;
    cout << "Total jarak: " << endVertex->jarak << " km" << endl;
}
