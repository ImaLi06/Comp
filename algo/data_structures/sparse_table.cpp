struct STable {  // (min, max, gcd, &, |)
  typedef ll tn; // node type
  static tn oper(tn a, tn b) { return min(a, b); }
  vector<vector<tn>> st;
  int n;
  STable(int n) : st(__lg(n) + 1, vector<tn>(n)), n(n) {}
  void init(vector<tn> &a) {
    st[0] = a;
    for (int k = 1; k < st.size(); k++)
      for (int i = 0; i + (1 << k) <= n; i++)
        st[k][i] = oper(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
  }
  tn query(int a, int b) { // [a,b), a < b
    int k = __lg(b - a);
    return oper(st[k][a], st[k][b - (1 << k)]);
  }
};
