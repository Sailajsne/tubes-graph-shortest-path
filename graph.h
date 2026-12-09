#ifndef GRAPH_H                 
#define GRAPH_H

#include <iostream>
#include <string>
using namespace std;


const int Limit = 999999;       // penanda "belum terjangkau" (pengganti tak hingga)

struct vertex;                  // deklarasi awal, supaya edge bisa menunjuk ke vertex

struct edge {                   // edge = satu jalur
    vertex* tujuan;             // daerah yang dituju
    int bobot;                  // jarak jalur
    edge* next;                 // jalur berikutnya milik daerah yang sama
};

struct vertex {                 // vertex = satu daerah
    string nama;           // nama daerah
    edge* edges;                // daftar jalur dari daerah ini
    vertex* next;               // daerah berikutnya di graph
    int jarak;                  // jarak sementara dari asal (untuk Dijkstra)
    vertex* prev;               // daerah sebelumnya di rute terpendek
    bool dikunjungi;            // true jika jarak sudah final
};

struct Graph {                  // graph = penunjuk ke daerah pertama
    vertex* head;
};

void buatGraph(Graph &g);                                       // membuat graph kosong
vertex* cariVertex(Graph &g, string nama);                      // mencari daerah, NULL jika tidak ada
bool tambahVertex(Graph &g, string nama);                       // menambah daerah
bool tambahEdge(Graph &g, string asal, string tujuan, int bobot);   // menambah jalur dua arah
void tampilGraph(Graph &g);                                     // menampilkan graph
void cariRute(Graph &g, string asal, string tujuan);            // mencari dan mencetak rute terpendek

#endif