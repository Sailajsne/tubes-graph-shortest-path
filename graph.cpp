#include "graph.h"
#include <iostream>
#include <cctype>
using namespace std;

static string hurufKecil(string teks) { 
    for (char &c : teks) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return teks;
}

void buatGraph(Graph &g) {
    g.head = nullptr;
}

vertex* cariVertex(Graph &g, string nama) {
    for (vertex* c = g.head; c != nullptr; c = c->next){
        if (hurufKecil(c->nama) == hurufKecil(nama)) {
            return c;
        }
    }
    return nullptr;
}

bool tambahVertex(Graph &g, string nama) {
    if (cariVertex(g, nama) != nullptr) return false;
    vertex* v = new vertex;
    v->nama = nama;
    v->edges = nullptr;
    v->next = g.head;
    v->jarak = Limit;
    v->prev = nullptr;
    v->dikunjungi = false;
    g.head = v;
    return true;
}

bool adaJalur(vertex* a, vertex* b) {
    for (edge* e = a->edges; e != nullptr; e = e->next) {
        if (e->tujuan == b) return true;
    }
    return false;
}

bool tambahEdge(Graph &g, string asal, string tujuan, int bobot) {
    vertex* a = cariVertex(g, asal);
    vertex* b = cariVertex(g, tujuan);
    if (a == nullptr || b == nullptr || a == b || adaJalur(a, b)) return false;

    edge* e1 = new edge;
    e1->tujuan = b;
    e1->bobot = bobot;
    e1->next = a->edges;
    a->edges = e1;

    edge* e2 = new edge;
    e2->tujuan = a;
    e2->bobot = bobot;
    e2->next = b->edges;
    b->edges = e2;
    return true;
}

void tampilGraph(Graph &g) {
    for (vertex* c = g.head; c != nullptr; c = c->next) {
        cout << "Daerah: " << c->nama << endl;
        for (edge* e = c->edges; e != nullptr; e = e->next) {
            cout << "  " << c->nama << "  -> " << e->tujuan->nama << " (" << e->bobot << " km)" << endl;
        }
        cout << "-------" << endl;
    }
    
}

bool jalankanDijkstra(Graph &g, string asal) {
    vertex* start = cariVertex(g, asal);
    if (start == nullptr) return false;

    for (vertex* c = g.head; c != nullptr; c = c->next) { // mencari semua vertex
        c->jarak = Limit; 
        c->prev = nullptr;
        c->dikunjungi = false;
    }
    start->jarak = 0;

    while (true) { 
        vertex* minV = nullptr; // jarak sementara
        int minD = Limit;
        for (vertex* c = g.head; c != nullptr; c = c->next) { 
            if (!c->dikunjungi && c->jarak < minD) {
                minD = c->jarak;
                minV = c;
            }
        }
        if (minV == nullptr) break; 
        minV->dikunjungi = true;

        for (edge* e = minV->edges; e != nullptr; e = e->next) { // cek edges 
            vertex* nb = e->tujuan; 
            if (!nb->dikunjungi && minV->jarak + e->bobot < nb->jarak) {
                nb->jarak = minV->jarak + e->bobot;
                nb->prev = minV;
            }
        }
    }
    return true;
}

void cetakNama(vertex* v) {
    if (v->prev != nullptr) {
        cetakNama(v->prev);
        cout << " -> ";
    }
    cout << v->nama;
}

void cetakJarak(vertex* v) {
    if (v->prev != nullptr) {
        cetakJarak(v->prev);
        cout << "  " << v->prev->nama << " -> " << v->nama
             << " = " << v->jarak - v->prev->jarak << " km\n";
    }
}

void cetakRute(vertex* tujuan) {
    cout << "Rute terpendek     : ";
    cetakNama(tujuan);
    cout << "\nJarak antar vertex :\n";
    cetakJarak(tujuan);
    cout << "Total jarak tempuh : " << tujuan->jarak << " km" << endl;
}

void cariRute(Graph &g, string asal, string tujuan) {
    if (!jalankanDijkstra(g, asal)) {
        cout << "Daerah asal tidak ditemukan." << endl;
        return;
    }
    vertex* t = cariVertex(g, tujuan);
    if (t == nullptr) {
        cout << "Daerah tujuan tidak ditemukan." << endl;
        return;
    }
    if (t == cariVertex(g, asal)) {
        cout << "Asal dan tujuan sama, jarak 0 km." << endl;
        return;
    }
    if (t->jarak == Limit) {
        cout << "Tidak ada rute dari " << asal << " ke " << tujuan << "." << endl;
        return;
    }
    cetakRute(t);
}