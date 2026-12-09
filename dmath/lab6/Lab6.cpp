#include "List.h"
#include <string>

const int n = 11;
vector<vector<int>> matrix(n+1, vector<int>(n+1, 0));
vector<bool> visited(n+1, false);
vector<int> dfsnumber(n+1, 0);
vector<int> bfsnumber(n+1, 0);
vector<pair<int, int>> tree;
vector<int> callStack;
int number = 1;

void resetData(){
    visited.assign(n+1, false);
    dfsnumber.assign(n+1, 0);
    bfsnumber.assign(n+1, 0);
    tree.clear();
    callStack.clear();
    number = 1;
}

void printCalls(){
    if(callStack.empty()){
        cout << "NULL";
        return;
    }
    for(int k = (int)callStack.size() - 1; k >= 0; k--)   
        cout << "v" << callStack[k] << " ";
}

void printResult(const vector<int>& num, const string& name){
    cout << "\n" << name << " numbers:\n";
    for(int i = 1; i <= n; i++)
        cout << "v" << i << " = " << num[i] << "\n";
    cout << "\nTree edges:\n";
    for(auto& e : tree)
        cout << "v" << e.first << " - v" << e.second << "\n";
}

void DFS(int vertex){
    visited[vertex] = true;
    dfsnumber[vertex] = number++;
    callStack.push_back(vertex);

    cout << "v" << vertex << "   " << dfsnumber[vertex] << "    ";
    printCalls();
    cout << "\n";

    for(int i = 1; i <= n; i++){
        if(matrix[vertex][i] == 1 && !visited[i]){
            tree.push_back({vertex, i});
            DFS(i);
        }
    }

    callStack.pop_back();            
    cout << "-    -     ";
    printCalls();
    cout << "\n";
}

void dfsIterative(int start){
    Node* stack = nullptr;

    visited[start] = true;
    dfsnumber[start] = number++;
    push(stack, start);

    cout << "v" << start << "   " << dfsnumber[start] << "    ";
    printStack(stack);
    cout << "\n";

    while(stack != nullptr){
        int v = show(stack);
        bool found = false;
        for(int i = 1; i <= n; i++){
            if(matrix[v][i] == 1 && !visited[i]){
                tree.push_back({v, i});
                visited[i] = true;
                dfsnumber[i] = number++;
                push(stack, i);
                found = true;

                cout << "v" << i << "   " << dfsnumber[i] << "    ";
                printStack(stack);
                cout << "\n";
                break;
            }
        }
        if(!found){
            pop(stack);
            cout << "-    -     ";
            printStack(stack);
            cout << "\n";
        }
    }
}

void bfsIterative(int start){
    Node* front = nullptr;
    Node* rear = nullptr;

    visited[start] = true;
    bfsnumber[start] = number++;
    enqueue(front, rear, start);

    cout << "v" << start << "   " << bfsnumber[start] << "    ";
    printQueue(front);
    cout << "\n";

    while(front != nullptr){
        int v = front_val(front);
        bool found = false;
        for(int i = 1; i <= n; i++){
            if(matrix[v][i] == 1 && !visited[i]){
                tree.push_back({v, i});
                visited[i] = true;
                bfsnumber[i] = number++;
                enqueue(front, rear, i);
                found = true;

                cout << "v" << i << "   " << bfsnumber[i] << "    ";
                printQueue(front);
                cout << "\n";
                break;
            }
        }
        if(!found){
            dequeue(front, rear);
            cout << "-    -     ";
            printQueue(front);
            cout << "\n";
        }
    }
}

bool check(){
    for(int i = 1; i <= n; i++){
        for(int j = i + 1; j <= n; j++){
            if(matrix[i][j] != matrix[j][i]){
                return false;
            }
        }
    }
    return true;
}

int main(){
    int start = 1;

    vector<pair<int, int>> edges = {
        {1,2}, {1,3}, {1,4}, {2,5}, {2,6}, {3,4}, {3,6}, {4,8}, {4,7}, {6,7}, {6,9}, {6,10}, {6,11}
    };

    for(auto& e : edges){
        matrix[e.first][e.second] = 1;
        matrix[e.second][e.first] = 1;
    }

    if(!check()){
        cout << "matrix is not symetric\n";
        return -1;
    }

    cout << "Matrix:\n";
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= n; j++)
            cout << matrix[i][j] << " ";
        cout << "\n";
    }

    cout << "\n1 - DFS non-recursive\n"
    << "2 - DFS recursive\n"
    << "3 - BFS\n"
    << "0 - Exit\n> ";
    int choice;
    cin >> choice;
    switch(choice){

        case 1:
        resetData();
        cout << "\nIterative DFS\nVertex DFS  Stack\n";
        dfsIterative(start);
        printResult(dfsnumber, "DFS");
        break;
        
        case 2:
        resetData();
        cout << "\nRecursive DFS\nVertex DFS  Stack\n";
        DFS(start);
        printResult(dfsnumber, "DFS");
        break;

        case 3:
        resetData();
        cout << "\nBFS\nVertex BFS  Queue\n";
        bfsIterative(start);
        printResult(bfsnumber, "BFS");
        break;

        default:
        cout << "ERROR";
        break;


    }
    return 0;
}