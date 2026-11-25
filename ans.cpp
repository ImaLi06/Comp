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
void generate_subsets(vector<ll> &inter, ll obj, ll act, int i, int m,
                      vector<ll> &primes) {
  if (act > obj)
    return;
  if (i == primes.size()) {
    if (m == 0)
      return;
    if (m % 2 == 0)
      act *= -1;
    inter.push_back(act);
    return;
  }
  ll pdivi = act / gcd(act, primes[i]);
  if (pdivi <= obj / primes[i]) {
    ll nlcm = pdivi * primes[i];
    generate_subsets(inter, obj, nlcm, i + 1, m + 1, primes);
  }
  generate_subsets(inter, obj, act, i + 1, m, primes);
}
void solve() {
  ll a, b;
  cin >> a >> b;
  vector<ll> primes, minprimes;
  ll auxb = b;
  ll gcdd = gcd(a, b);
  for (ll i = 2; i * i <= auxb; i++) {
    if (auxb % i == 0) {
      if (i >= gcdd)
        primes.push_back(i);
      else
        minprimes.push_back(i);
    }
    while (auxb % i == 0)
      auxb /= i;
  }
  if (auxb > 1 && auxb >= gcdd)
    primes.push_back(auxb);
  for (int i = 0; i < minprimes.size(); i++) {
    auxb = b;
    ll newv = 1;
    while (auxb % minprimes[i] == 0 && newv < gcdd) {
      newv *= minprimes[i];
      auxb /= minprimes[i];
    }
    if (newv >= gcdd)
      primes.push_back(newv);
  }
  vector<ll> intersections;
  ll obj = a + b - 1;
  generate_subsets(intersections, obj, gcdd, 0, 0, primes);
  ll tot = (obj / gcdd) - ((a - 1) / gcdd);
  ll res = 0;
  for (int i = 0; i < intersections.size(); i++) {
    res += (obj / intersections[i]) - (a / intersections[i]);
  }
  print(primes);
  cout << tot - res << "\n";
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
