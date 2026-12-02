#include <iostream>
#include <vector>
using namespace std;


int main(){
    const int INF = INT_MAX;
    const int N = 10;

    vector<vector<int>> Adj(N+1, vector<int>(N+1, INF));
    for(int i = 1; i <= N; i++){
        Adj[i][i] = 0;
    }
    vector<int> Length(N+1, vector<int>(N+1, INF));
    vector<bool> Label(N+1, vector<bool>(N+1, false));
    vector<int> Vertex(N+1);

    return 0;
}