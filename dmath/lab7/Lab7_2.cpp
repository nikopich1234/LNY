#include <iostream>
#include <windows.h>
#include "List.h"
using namespace std;

const int n = 6;
const int INF = 1000000;

int d[n][n] = {
    {0,   1,   6,   INF, INF, INF},
    {INF, 0,   4,   INF, -2,  INF},
    {INF, INF, 0,   INF, 5,   3},
    {2,   INF, INF, 0,   -5,  INF},
    {INF, INF, INF, 8,   0,   4},
    {INF, INF, INF, INF, INF, 0}
};
int p[n][n];

void printMatrices(int k) {
    cout << "\nd(" << k << "):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (d[i][j] == INF) cout << "inf\t";
            else cout << d[i][j] << "\t";
        }
        cout << "\n";
    }
    cout << "p(" << k << "):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << p[i][j] << "\t";
        }
        cout << "\n";
    }
}

void printPath(int from, int to) {
    if (d[from - 1][to - 1] == INF) {
        cout << "Шляху немає\n";
        return;
    }

    Node* stack = nullptr;
    int v = to;
    while (v != from) {
        push(stack, v);
        v = p[from - 1][v - 1];
    }
    push(stack, from);

    cout << "Довжина " << d[from - 1][to - 1] << ", шлях: ";
    while (stack != nullptr) {
        cout << "v" << show(stack) << " ";
        pop(stack);
    }
    cout << "\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j) p[i][j] = i + 1;
            else p[i][j] = 0;
        }
    }
    printMatrices(0);

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (d[i][k] != INF && d[k][j] != INF && d[i][k] + d[k][j] < d[i][j]) {
                    d[i][j] = d[i][k] + d[k][j];
                    p[i][j] = p[k][j];
                }
            }
        }
        printMatrices(k + 1);

        for (int i = 0; i < n; i++) {
            if (d[i][i] < 0) {
                cout << "Є цикл від'ємної довжини\n";
                return 0;
            }
        }
    }

    int from, to;
    cout << "\nПочаткова вершина: ";
    cin >> from;
    cout << "Кінцева вершина: ";
    cin >> to;
    printPath(from, to);
    return 0;
}