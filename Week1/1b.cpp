#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

//from day D, how many days to count to reach the expected X.

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr); //แก้ผูก cin cout เวลา cout ก็จะพ่นคำตอบทีเดียว

    int n, q;
    cin >> n >> q;
    vector<long long> p(n + 1, 0); //ขยับindex ให้ตรงกับวัน
    vector<int> ans(q); //รับคำตอบของแต่ละคำถาม

    //loop input
    for (int i = 1; i <= n; i++){
        long long a; //ยอดขายวันเดียว
        cin >> a;
        p[i] = p[i - 1] + a; //รวมยอด
    }

    //loop q คำภาม
    for (int i = 0; i < q; i++){
        int s;
        long long x;
        cin >> s >> x;

        //target = ยอมรวมวันก่อนๆ + เป้า x 
        long long target = p[s-1] + x;

        //จากวันที่ s หา p ที่ >= target   -p.begin() : ห่างจากหัวแถวกี่ช่อง
        int j = lower_bound(p.begin() + s, p.end(), target) - p.begin();


        if (j == n+1){ //ถ้า j == N+1 คือมันไม่เจอ
            ans[i] = -1;
        } else{ 
            ans[i] = j-s+1; //นับจากวันที่ s ถึง j
        }
    }

    for (int i = 0; i < q; i++){
        cout << ans[i] << '\n';
    }
    return 0;
}
