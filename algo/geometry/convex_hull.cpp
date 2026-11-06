vector<pt> chull(vector<pt> p) {
  sort(p.begin(), p.end()); // first x, then y
  p.erase(unique(p.begin(), p.end()), p.end());
  int n = p.size();
  if (n <= 1)
    return p;
  vector<pt> r;
  for (int i = 0; i < n; i++) { // lower hull
    while (r.size() >= 2 && r.back().left(r[r.size() - 2], p[i]))
      r.pop_back();
    r.push_back(p[i]);
  }
  r.pop_back();
  int k = r.size(), pr = k - 1;
  for (int i = n - 1; i >= 0; i--) { // upper hull
    while ((int)r.size() >= k + 2 && r.back().left(r[r.size() - 2], p[i]))
      r.pop_back();
    while (pr >= 0 && p[i] < r[pr])
      pr--;
    if (pr < 0 || !(p[i] == r[pr])) // skip points already in lower hull
      r.push_back(p[i]);
  }
  return r;
}
bool inside(vector<pt> &h, pt p) {
  int n = h.size();
  if (n == 0)
    return false;
  if (n == 1)
    return p == h[0];
  if (n == 2) {
    return abs((h[1] - h[0]) % (p - h[0])) <= EPS &&
           (p - h[0]) * (p - h[1]) <= EPS;
  }
  for (int i = 0; i < n; i++) {
    pt a = h[i], b = h[(i + 1) % n];
    if (p.left(b, a))
      return false;
  }
  return true;
}
bool inside_log(vector<pt> &h, pt p) {
  int n = h.size();
  if (n < 3)
    return inside(h, p);
  if ((h[1] - h[0]) % (p - h[0]) < -EPS)
    return false;
  if ((h[n - 1] - h[0]) % (p - h[0]) > EPS)
    return false;
  int lo = 1, hi = n - 1;
  while (hi - lo > 1) {
    int mid = (lo + hi) / 2;
    if ((h[mid] - h[0]) % (p - h[0]) >= -EPS)
      lo = mid;
    else
      hi = mid;
  }
  return !p.left(h[lo + 1], h[lo]);
}
