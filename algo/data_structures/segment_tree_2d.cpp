struct STree2D {                // iterative, oper must be commutative
  typedef ll tn;                // node type
  static constexpr tn NEUT = 0; // operation neutral
  static tn oper(tn a, tn b) { return a + b; }
  vector<vector<tn>> st;
  int n, m;
  STree2D(int n, int m) : st(2 * n, vector<tn>(2 * m, NEUT)), n(n), m(m) {}
  void init(vector<vector<tn>> &a) {
    for (int i = 0; i < n; i++)
      for (int j = 0; j < m; j++)
        st[i + n][j + m] = a[i][j];
    for (int i = 0; i < n; i++)
      for (int j = m - 1; j; --j)
        st[i + n][j] = oper(st[i + n][j << 1], st[i + n][j << 1 | 1]);
    for (int i = n - 1; i; --i)
      for (int j = 0; j < 2 * m; j++)
        st[i][j] = oper(st[i << 1][j], st[i << 1 | 1][j]);
  }
  void upd(int x, int y, tn v) { // a[x][y] = v
    st[x + n][y + m] = v;
    for (int j = y + m; j > 1; j >>= 1)
      st[x + n][j >> 1] = oper(st[x + n][j], st[x + n][j ^ 1]);
    for (int i = x + n; i > 1; i >>= 1)
      for (int j = y + m; j; j >>= 1)
        st[i >> 1][j] = oper(st[i][j], st[i ^ 1][j]);
  }
  tn query(int x0, int x1, int y0, int y1) { // [x0,x1) x [y0,y1)
    tn r = NEUT;
    for (int i0 = x0 + n, i1 = x1 + n; i0 < i1; i0 >>= 1, i1 >>= 1) {
      int t[4], q = 0;
      if (i0 & 1)
        t[q++] = i0++;
      if (i1 & 1)
        t[q++] = --i1;
      for (int k = 0; k < q; k++)
        for (int j0 = y0 + m, j1 = y1 + m; j0 < j1; j0 >>= 1, j1 >>= 1) {
          if (j0 & 1)
            r = oper(r, st[t[k]][j0++]);
          if (j1 & 1)
            r = oper(r, st[t[k]][--j1]);
        }
    }
    return r;
  }
};
