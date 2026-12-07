
#include <iostream>
#include <queue>
using namespace std;

#define MAX 5

int graph[MAX][MAX] = {0};
bool visited[MAX] = {false};

void addEdge(int u, int v)
{
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void BFS(int start)
{
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty())
    {
        int vertex = q.front();
        q.pop();

        cout << char('A' + vertex) << " ";

        for (int i = 0; i < MAX; i++)
        {
            if (graph[vertex][i] == 1 && visited[i] == false)
            {
                visited[i] = true;
                q.push(i);
            }
        }
    }
}

int main()
{
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(1, 4);
    addEdge(2, 4);

    cout << "BFS Traversal: ";

    BFS(0);

    return 0;
}
