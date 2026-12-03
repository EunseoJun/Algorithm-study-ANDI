dp = [0] * 16
n = int(input())
v = [0] * (n+1)
for i in range(1, n+1):
  t, p = map(int, input().split())
  v[i] = (t, p)
  dp[i] = max(dp[i], dp[i-1])
  if(i + v[i][0] - 1 <= n):
    dp[i + v[i][0] - 1] = max(dp[i + v[i][0] - 1], dp[i-1] + v[i][1])

print(dp[n])

