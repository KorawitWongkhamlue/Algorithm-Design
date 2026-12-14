#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, Q;
    long long S;
    if (!(cin >> N >> S >> Q)) return 0;

    
    vector<int> l(Q), r(Q); //ช่วงคำถาม q เริ่มตำแหน่งไหน เช่น l[0] r[0] คือคำถามแรก
    vector<long long> min_ans(Q, 3000000000LL); //ค่า min เริ่มต้นใส่สูงๆ ได้ ทุก Q ช่อง


    //วนรับ lr จน q คำถาม O(Q)
    for (int q = 0; q < Q; q++) {
        cin >> l[q] >> r[q];
    }

    
    long long current_a = S; //ตัวแปร a ปัจจุบัน

    //O(NxQ)
    for (int i = 1; i <= N; i++) {
        
        for (int q = 0; q < Q; q++) { //O(Q)
            if (i >= l[q] && i <= r[q]) { //ถ้า i อยู๋ระหว่างช่วง L R
                min_ans[q] = min(min_ans[q], current_a); //เทียบ min กับตัว a ปัจ แล้วเก็บ
            }
        }

        //อัพเดทค่า current
        current_a = (current_a * 48271LL) % 2147483647LL;
    }

    //O(Q)
    //loop อ่านคำตอบทีละคำถาม
    for (int q = 0; q < Q; q++) {
        cout << min_ans[q] << "\n";
    }

    return 0;
}