#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
using namespace std;

const int Limit = 999999999;

struct vertex;

struct edge {
    vertex* tujuan;
    int bobot;
    edge* next;
};

struct vertex {
    string nama;
    edge* edges;
    vertex* next;
    int jarak;
    vertex* prev;
    bool dikunjungi;
};

struct Graph {
    vertex* head;
};

void buatGraph(Graph &g);
vertex* cariVertex(Graph &g, string nama);
bool tambahVertex(Graph &g, string nama);
bool adaJalur(vertex* a, vertex* b);
bool tambahEdge(Graph &g, string asal, string tujuan, int bobot);
void tampilGraph(Graph &g);
bool jalankanDijkstra(Graph &g, string asal);
void cetakRute(vertex* tujuan);
void cariRute(Graph &g, string asal, string tujuan);

#endif