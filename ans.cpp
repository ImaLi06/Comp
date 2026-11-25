#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
using u64 = std::uint64_t;
const double PI = acos(-1.0);
const double EG = 0.57721566490153286;
#define MAXN 1000
#define MOD 1000000007
#define INF 1e9
#define fi first
#define se second
#define print(v)                                                               \
  for (auto &x : v)                                                            \
    cout << x << ' ';                                                          \
  cout << '\n'
#define printm(m)                                                              \
  for (auto &row : m) {                                                        \
    for (auto &x : row)                                                        \
      cout << x << ' ';                                                        \
    cout << '\n';                                                              \
  }
ll phi(ll n) { // O(sqrt n)
  ll r = n;
  for (ll p = 2; p * p <= n; p++)
    if (n % p == 0) {
      while (n % p == 0)
        n /= p;
      r -= r / p;
    }
  if (n > 1)
    r -= r / n;
  return r;
}
void solve() {
  ll a, b, n;
  cin >> a >> b >> n;
}
int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int tt = 1;
  cin >> tt;
  while (tt--) {
    solve();
  }
}
