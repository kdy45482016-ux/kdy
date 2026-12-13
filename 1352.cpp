#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 추
    int n;
    cin >> n;

    vector<int> arr(n);
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // 구슬
    int m;
    cin >> m;

    vector<int> marble(m);
    for(int i = 0; i < m; i++) {
        cin >> marble[i];
    }

    // 계산
    int ma = 40000;
    vector<vector<int>> memo(n + 1, vector<int>(ma * 2 + 1, false)); // 음수 위치 저장 필요

    memo[0][ma] = true;

    for(int i = 1; i <= n; i++) {
        // 이전 값 가져오기
        vector<int> temp;
        for(int j = 0; j < ma * 2 + 1; j++) {
            if(memo[i-1][j]) temp.push_back(j);
        }

        int idx = arr[i-1];
        memo[i][ma + idx] = true;
        memo[i][ma - idx] = true;

        for(auto a : temp) {
            memo[i][a] = true;
            if(a - idx >= 0) memo[i][a - idx] = true;
            if(a + idx < ma * 2 + 1) memo[i][a + idx] = true;
        }
    }

    for(auto a : marble) {
        cout << (memo[n][ma + a] ? "Y " : "N ");
    }
    cout << "\n";
}