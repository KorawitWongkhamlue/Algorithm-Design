#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> adj;
vector<bool> visited;
int cnt = 0;

void dfs(int u){
    visited[u] = true;
    cnt++;
    for (int i = 0; i < adj[u].size(); i++){
        int v = adj[u][i];
        if (!visited[v]){
            dfs(v);
        }
    }
}


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N,M;
    int gcnt = 0;
    int max_gp = 0;

    cin >> N >> M ;

    //assign size for adj and visited jaaaa
    adj.assign(N+1, vector<int>());
    visited.assign(N+1,false);

    //วนอ่าน M คู่

    for (int i = 0; i < M; i++){
        int u,v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (int i = 1 ; i <= N; i++){
        if (!visited[i]){
            cnt = 0;
            dfs(i);
            gcnt++;
        }

        max_gp = max(cnt,max_gp);
    }

    cout << gcnt << " " << max_gp << '\n';
}