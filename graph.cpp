#include "graph.h"
#include <iostream>
using namespace std;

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
    // Implementasi algoritma Dijkstra untuk mencari rute terpendek
    // Inisialisasi semua vertex
    vertex* current = g.head;
    while (current != nullptr) {
        current->jarak = Limit;
        current->prev = nullptr;
        current->dikunjungi = false;
        current = current->next;
    }

    vertex* startVertex = cariVertex(g, asal);
    if (startVertex == nullptr) {
        cout << "Daerah asal tidak ditemukan." << endl;
        return;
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
    vertex* endVertex = cariVertex(g, tujuan);
    if (endVertex == nullptr || endVertex->jarak == Limit) {
        cout << "Tidak ada rute dari " << asal << " ke " << tujuan << "." << endl;
        return;
    }

    cout << "Rute terpendek dari " << asal << " ke " << tujuan << ": ";
    vertex* pathVertex = endVertex;
    while (pathVertex != nullptr) {
        cout << pathVertex->nama;
        if (pathVertex->prev != nullptr) {
            cout << " <- ";
        }
        pathVertex = pathVertex->prev;
    }
    cout << endl;
