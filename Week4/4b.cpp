#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    //อ่านตาราง & หา S
    int R, C;
    cin >> R >> C ;

    vector<string> grid(R);
    for (int i = 0; i < R;i++){
        cin >> grid[i];
    }

    //หา S row และ S column
    int sr = 0, sc = 0;
    for (int i = 0; i < R; i++){
        for (int j = 0 ; j < C; j++){
            if ( grid[i][j] == 'S'){
                sr = i;
                sc = j;
                break;
            }
        }
    }

    //bfs หาจำนวนก้าว
    vector<vector<int>> dist(R, vector<int>(C,-1)); //-1 ตั้ง unvisited ในตัว
    vector<vector<int>> dir(R, vector<int>(C, -1));
    queue<pair<int,int>> q;

    dist[sr][sc] = 0;
    q.push({sr,sc});
//               u d l r
    int dr[4] = {-1,1,0,0};
    int dc[4] = {0,0,-1,1};

    //ตารางการเดิน
    while (!q.empty()){
        //รับข้อมูลช่องปัจจุบัน
        int r = q.front().first;
        int c = q.front().second;
        q.pop();

        for (int k = 0; k < 4; k++){
            int newr = r + dr[k];
            int newc = c + dc[k];

            //หลุดตาราง
            if ( newr < 0 || newr >= R || newc < 0 || newc >= C){ continue;}

            //กำแพง
            if (grid[newr][newc] == '#'){continue;}

            //เคยเจอ
            if (dist[newr][newc] != -1){continue;}

            //จดระยะ
            dist[newr][newc] = dist[r][c] + 1;
            q.push({newr,newc});
            dir[newr][newc] = k;
        }
    }

    //cout << dist[3][1] << "\n";
    
    //find Exit
    int er = -1, ec = -1;

    for (int i = 0; i < R; i++){
        for (int j = 0; j < C; j++){
            if (grid[i][j] != 'E') continue;
            if (dist[i][j] == -1) continue;

            if (er == -1 || dist[i][j] < dist[er][ec]){
                er = i;
                ec = j;
            }
        }
    }

    if (er == -1){
        cout << -1;
        return 0;
    }

    cout << dist[er][ec] << "\n";
    string path = "";
    string name = "UDLR";
    int r = er, c = ec;

    while (r != sr || c != sc){
        int k = dir[r][c];
        path += name[k];
        r = r - dr[k];
        c = c - dc[k];
    }

    reverse(path.begin(), path.end());
    cout << path << "\n";
}
