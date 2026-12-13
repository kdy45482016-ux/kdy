#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Gem {
    int w;  // 무게
    int p;  // 가치

    const bool operator<(const Gem& r) const {
        if(w != r.w) return w < r.w;
        return p > r.p; 
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, w;
    cin >> n >> w;

    vector<Gem> gems(n);
    for(int i = 0; i < n; i++) {
        cin >> gems[i].w >> gems[i].p;
    }
    sort(gems.begin(), gems.end());

    vector<int> dp(w + 1, 0);

    for(auto gem : gems) {
        for(int i = w; i >= gem.w; i--) {
            dp[i] = max(dp[i], dp[i - gem.w] + gem.p);
        }
    }

    cout << dp[w] << "\n";
}