#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, K;
    if (!(cin >> N >> K)) return 0;

    
    priority_queue<long long, vector<long long>, greater<long long>> minHeap;

    for (int i = 0; i < N; ++i) {
        long long fileSize;
        cin >> fileSize;
        minHeap.push(fileSize);
    }

    
    if (N <= 1) {
        cout << 0 << "\n";
        return 0;
    }

    
    int remainder = (N - 1) % (K - 1);
    if (remainder != 0) {
        int dummyCount = (K - 1) - remainder;
        for (int i = 0; i < dummyCount; ++i) {
            minHeap.push(0);
        }
    }

    long long totalCost = 0;

    while (minHeap.size() > 1) {
        long long mergedSize = 0;
        
        for (int i = 0; i < K && !minHeap.empty(); ++i) {
            mergedSize += minHeap.top();
            minHeap.pop();
        }
        totalCost += mergedSize;
        minHeap.push(mergedSize);
    }

    cout << totalCost << "\n";

    return 0;
}