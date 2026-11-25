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

const int PHI_MAX = 1000000;
int ph[PHI_MAX + 1];
void phi_sieve() { // phi of 1..PHI_MAX, O(N log log N)
  iota(ph, ph + PHI_MAX + 1, 0);
  for (int i = 2; i <= PHI_MAX; i++)
    if (ph[i] == i) // i is prime
      for (int j = i; j <= PHI_MAX; j += i)
        ph[j] -= ph[j] / i;
}
// with spf_sieve: for n <= SIEVE_MAX, O(log n):
//   r = n; while (n > 1) { p = spf[n]; r -= r / p; while (n % p == 0) n /= p; }
// with pollard_rho fact(n) for n up to 1e18: same formula over the distinct primes
// Euler: gcd(a,m)=1 -> a^phi(m) = 1 (mod m)
// huge exponent: a^b mod m = a^(b mod phi(m) + phi(m)) mod m  if b >= log2(m)  (works for any a)
