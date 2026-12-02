#include <iostream>
#include <windows.h>
#include "List.h"
using namespace std;

const int N = 7;
const int INF = 1000000;

int Adj[N][N] = {
    {0,   1,   5,   INF, INF, INF, INF},
    {INF, 0,   3,   INF, 2,   8,   20},
    {INF, INF, 0,   INF, INF, 4,   INF},
    {INF, INF, 9,   0,   INF, INF, INF},
    {INF, INF, INF, INF, 0,   INF, INF},
    {INF, INF, INF, INF, INF, 0,   7},
    {INF, INF, INF, INF, INF, INF, 0}
};

int Length[N];
bool Label[N];
int Vertex[N];

void dijkstra(int start) {
    for (int i = 0; i < N; i++) {
        Length[i] = INF;
        Label[i] = false;
        Vertex[i] = -1;
    }
    Length[start] = 0;
    Label[start] = true;

    int x = start;
    while (x != -1) {
        for (int v = 0; v < N; v++) {
            if (Label[v] == false && Adj[x][v] != INF && Length[x] + Adj[x][v] < Length[v]) {
                Length[v] = Length[x] + Adj[x][v];
                Vertex[v] = x;
            }
        }

        x = -1;
        int min = INF;
        for (int v = 0; v < N; v++) {
            if (Label[v] == false && Length[v] < min) {
                min = Length[v];
                x = v;
            }
        }

        if (x != -1) {
            Label[x] = true;
        }
    }
}

void printPath(int finish) {
    if (Length[finish] == INF) {
        cout << "До вершини " << finish << " шляху немає\n";
        return;
    }

    Node* stack = nullptr;
    int v = finish;
    while (v != -1) {
        push(stack, v);
        v = Vertex[v];
    }

    cout << "Вершина " << finish << ", довжина " << Length[finish] << ", шлях: ";
    while (stack != nullptr) {
        cout << "v" << show(stack) << " ";
        pop(stack);
    }
    cout << "\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    int choice, start, finish;
    cout << "1 - шлях між двома вершинами\n";
    cout << "2 - шляхи до всіх вершин\n";
    cin >> choice;

    cout << "Початкова вершина: ";
    cin >> start;
    dijkstra(start);

    if (choice == 1) {
        cout << "Кінцева вершина: ";
        cin >> finish;
        printPath(finish);
    }
    else {
        for (int i = 0; i < N; i++) {
            printPath(i);
        }
    }
    return 0;
}