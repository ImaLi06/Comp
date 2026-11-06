#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const double PI = acos(-1.0);
#define MAXN 300000
#define MOD 998244353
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
struct STreeP {
  typedef ll tn;                // node type
  static constexpr tn NEUT = 0; // operation neutral
  static tn oper(tn a, tn b) { return a + b; }
  vector<tn> st;
  vector<int> L, R; // children, node 0 = empty tree (all NEUT)
  int n, rt;        // rt = last root
  STreeP(int n) : st(1, NEUT), L(1, 0), R(1, 0), n(n), rt(0) {}
  int new_node(tn v, int l = 0, int r = 0) {
    st.push_back(v);
    L.push_back(l);
    R.push_back(r);
    return (int)st.size() - 1;
  }
  int init(int s, int e, vector<tn> &a) {
    if (s + 1 == e)
      return new_node(a[s]);
    int m = (s + e) / 2, l = init(s, m, a), r = init(m, e, a);
    return new_node(oper(st[l], st[r]), l, r);
  }
  int upd(int k, int s, int e, int p, tn v) {
    int ks = new_node(st[k], L[k], R[k]);
    if (s + 1 == e) {
      st[ks] = v;
      return ks;
    }
    int m = (s + e) / 2, c;
    if (p < m)
      c = upd(L[ks], s, m, p, v), L[ks] = c;
    else
      c = upd(R[ks], m, e, p, v), R[ks] = c;
    st[ks] = oper(st[L[ks]], st[R[ks]]);
    return ks;
  }
  tn query(int k, int s, int e, int a, int b) {
    if (e <= a || b <= s)
      return NEUT;
    if (a <= s && e <= b)
      return st[k];
    int m = (s + e) / 2;
    return oper(query(L[k], s, m, a, b), query(R[k], m, e, a, b));
  }
  int init(vector<tn> &a) { return rt = init(0, n, a); }          // optional
  int upd(int k, int p, tn v) { return rt = upd(k, 0, n, p, v); } // a[p] = v
  int upd(int p, tn v) { return upd(rt, p, v); }                 // on last root
  tn query(int k, int a, int b) { return query(k, 0, n, a, b); } // [a,b)
};
// usage: STreeP st(n); int r0 = st.init(a); int r1 = st.upd(r0, p, v);
//        st.query(r1, a, b); each upd returns the root of a new version
void solve() {}
int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int tt = 1;
  // cin >> tt;
  while (tt--) {
    solve();
  }
}
