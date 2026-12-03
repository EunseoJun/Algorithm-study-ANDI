#include <bits/stdc++.h>
using namespace std;


int dp[16];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<pair<int, int>> v(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> v[i].first >> v[i].second;
    }

    for (int i = 1; i <= n; i++) {
        dp[i] = max(dp[i], dp[i - 1]);
        if (i + v[i].first - 1 <= n) {
            dp[i + v[i].first - 1] = max(dp[i + v[i].first - 1], dp[i - 1] + v[i].second);
        }
    }

    cout << dp[n] << "\n";
}