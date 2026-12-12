#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false); //ตัดการ sync กับ scanf, printf เร็วขึ้น
    cin.tie(NULL); //ตัดสัมพันกับ cout เร็ซขึ้น

    int N, Q; 
    if (!(cin >> N >> Q)) return 0; //check กันอ่านไม่สำเร็จ
    //ถ้าอ่านไม่สำเร็จมันจะส่งค่าขยะแล้วจะผิด

    //1.
    vector<int> power2(N + 1, 0); //N+1 คือปรับ index ให้ตรง

    //หา max_k = 2^k ไม่เกิน len 
    /*ใช้สูตร pow[len/2] + 1 เป็นการหาจำนวน k ครั้งที่จะได้ 2^k ที่ไม่เกิน len
        loop การเก็บค่า ทีละ len ไปเรื่อยๆๆในแต่ละกรณี len 
        +1 คือนับการหักรอบแรก ส่วน power[len/2] คือจำนวนึ่งที่หักได้หลังรอบแรก
        เริ่ม len = 2 เพราะตอน len = 1 เราทำไว้แล้ว ก็คือ k = 0;
    */
    for (int len = 2; len <= N; len++) {
        power2[len] = power2[len / 2] + 1;
        
    }

    int max_k = power2[N]; 
    

    /*จองจำนวนแถว
    vector ที่แต่ละช่องเป็น vector
    max_k + 1 จำนวนแถว
    แต่ละแถวเป็นอาเรย์ n+1 ช่อง ปรับตาม index
    */
    vector<vector<int>> min_val(max_k + 1, vector<int>(N + 1));

    //กรอก minval[k][i] ถ้า k = 0 ก็จะได้ค่านั้นๆอยู่แล้ว เลยรับมาเลย
    //5 2 8 2 9 3 4 1
//เก็บแถว 0
    for (int i = 1; i <= N; i++) {
        cin >> min_val[0][i];
    }

    
    //สร้างแถว 1,2,..max_k โดยแต่ละแถวใช่แถวก่อนหน้า
    /* 1 << k แปลว่า 2 ^ k 
    half = ความยาวก้อนซ้าย || ขวา: ใช้บอกจุดเริ่มก้อนขวา
    step = ความยาวช่วงทั้งหมด 
        1  2  3  4
        |half|half|
        |   step  |


    */
    for (int k = 1; k <= max_k; k++) {
        int half = 1 << (k - 1);
        int step = 1 << k; //2^k ช่วงที่สร้าง

        //i + step - 1 จะเช็คว่าไม่เกิน N
        for (int i = 1; i + step - 1 <= N; i++) {

            //เทียบก้อนซ้าย และ ขวา ดึงข้อมูลจาก min ที่เรากรอกไว้มา
            int left = min_val[k - 1][i];  // min เริ่มช่วง i
            int right = min_val[k - 1][i + half]; //min ช่วง
            min_val[k][i] = min(left, right); //เอามาเทียบท้ายสุด
            //กรอกข้อมูล
        }
    }

    //อ่าน
    while (Q--) {
        int l, r;
        cin >> l >> r;

        int len = r - l + 1; //ความยาวช่วงที่ถูกถาม
        int k = power2[len]; //เอาข้อมูล k ของ len
        int step = 1 << k; //ความยาวก้อนที่ใช้

        int ans_left = min_val[k][l]; //ดึงข้อมูลตำแหน่งช่วงครึ่งแรก
        int ans_right = min_val[k][r - step + 1]; //ดึงตำแหน่งช่วงครึ่งหลัง

        cout << min(ans_left, ans_right) << "\n"; 
        //cin.tie(NULL) ทำให้ออกมาทีเดียว 
    }
    

    return 0;
}