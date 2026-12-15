#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    //input
    int N, Q;
    if (!(cin >> N >> Q)) return 0;

    //O(logN)
    //เตรียม k ขั้นใหญ่สุด
    int max_k = 0;
    while ((1 << (max_k + 1)) <= N) {
        //ขณะที่ ลอง 2^ max_k+1 แล้วยังไม่เกิน N ตัว ให้เพิ่มค่าไปเรื่อยๆ
        max_k++;
    }

    //boss[k][i]
    vector<vector<int>> boss(max_k + 1, vector<int>(N + 1, 0));
    //เก็บข้อมูล depth ในแต่ละตำแหน่ง N
    vector<int> depth(N + 1, 0);

    //O(N)
    //loop[ input p]
    for (int i = 2; i <= N; i++) {
        int p;
        cin >> p; //รับ p
        boss[0][i] = p; //จดตำแหน่งบอสของ i ถ้ากระโดด 1 ขั้นจาก i จะเจอ p
        depth[i] = depth[p] + 1; //i ลึกกว่่า p เสมอ
    }

    //O(NlogN)(logNxN)
    //วนกรอก table 
    /*เริ่ม row k = 1 */
    for (int k = 1; k <= max_k; k++) {
        for (int i = 1; i <= N; i++) {
            int mid_boss = boss[k - 1][i]; //ครึ่งแรก 
            if (mid_boss != 0) { //ถ้าครึ่งแรกเป้น 0 ก็จะได้ 0 อยู่ดี เพราะช่อง i = 0 เป็น 0 อยู่แล้ว
                boss[k][i] = boss[k - 1][mid_boss]; //ครึ่งหลัง
            }
        }
    }

    
    //คำถาม
    while (Q--) {
        int u, v;
        cin >> u >> v;

        //ให้ u ลึกกว่าเสมอ จะได้ไม่ต้องหลายขึ้น
        if (depth[u] < depth[v]) {
            swap(u, v);
        }

       
        //เลื่อนชั้นเท่ากัน
        int diff = depth[u] - depth[v]; //ต้องขึ้นกี่   ขั้นให้เท่ากัน
        for (int k = 0; k <= max_k; k++) {
            if ((diff >> k) & 1) { 
                //diff >> k = เลื่อนขวา k มาไว้ขวาสุด
                // &1 ถามว่าขวาสุดเป็น 1 ไหม
                u = boss[k][u]; //ย้าย u ขึ้น ให้ u เป็น boss u ที่กระโดด 2^k  ชั้น
            }
        }

        
        // ถ้าปรับชั้นแล้ว u == v แสดงว่าเป็นตัวเดียวกัน จบเลย
        if (u == v) {
            cout << u << "\n";
            continue;
        }

        
        //ขั้นกระโดดพร้อมกัน
        
        for (int k = max_k; k >= 0; k--) {
            if (boss[k][u] != boss[k][v]) { //ถ้ากระโดดแล้วไม่เท่ากัน ให้อัปเดท uv
                u = boss[k][u]; //เลื่อนทั้งสอง
                v = boss[k][v];
            }
        }

        cout << boss[0][u] << "\n";
    }

    return 0;
}