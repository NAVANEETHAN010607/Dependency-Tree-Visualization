#include <iostream>
#include <vector>
#include <map>
#include <queue>

using namespace std;

void printTree(int node, vector<vector<int> >& adj, vector<string>& topics, int level)
{
    int i, j;

    for (i = 0; i < level; i++)
        cout << "   ";

    cout << "|-- " << topics[node] << endl;

    for (j = 0; j < adj[node].size(); j++)
        printTree(adj[node][j], adj, topics, level + 1);
}

int main()
{
    vector<string> topics;
    topics.push_back("Basics");
    topics.push_back("Variables");
    topics.push_back("Loops");
    topics.push_back("Functions");
    topics.push_back("OOP");
    topics.push_back("Data Structures");

    int n = topics.size();

    map<string, int> index;
    int i, j, k;

    for (i = 0; i < n; i++)
        index[topics[i]] = i;

    vector<vector<int> > adj(n);
    vector<int> indegree(n, 0);

    adj[index["Basics"]].push_back(index["Variables"]);
    indegree[index["Variables"]]++;

    adj[index["Variables"]].push_back(index["Loops"]);
    indegree[index["Loops"]]++;

    adj[index["Loops"]].push_back(index["Functions"]);
    indegree[index["Functions"]]++;

    adj[index["Functions"]].push_back(index["OOP"]);
    indegree[index["OOP"]]++;

    adj[index["OOP"]].push_back(index["Data Structures"]);
    indegree[index["Data Structures"]]++;

    queue<int> q;
    for (i = 0; i < n; i++)
        if (indegree[i] == 0)
            q.push(i);

    cout << "\n=== Curriculum Dependency Order ===\n\n";

    vector<int> order;

    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        order.push_back(u);

        for (i = 0; i < adj[u].size(); i++)
        {
            int v = adj[u][i];
            indegree[v]--;

            if (indegree[v] == 0)
                q.push(v);
        }
    }

    for (i = 0; i < order.size(); i++)
        cout << topics[order[i]] << endl;

    cout << "\n=== Curriculum Dependency Tree ===\n\n";

    for (i = 0; i < n; i++)
    {
        bool isRoot = true;

        for (j = 0; j < n; j++)
            for (k = 0; k < adj[j].size(); k++)
                if (adj[j][k] == i)
                    isRoot = false;

        if (isRoot)
            printTree(i, adj, topics, 0);
    }

    return 0;
}

