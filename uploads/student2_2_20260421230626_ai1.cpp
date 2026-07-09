#include <iostream>
#include <vector>

using namespace std;

long long power(long long base, long long exp) {
    long long res = 1;
    base %= 1000000007;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % 1000000007;
        base = (base * base) % 1000000007;
        exp /= 2;
    }
    return res;
}

long long modInverse(long long n) {
    return power(n, 1000000007 - 2);
}

const int MAX = 2000005;
long long fact[MAX], invFact[MAX];

void precompute() {
    fact[0] = 1;
    for (int i = 1; i < MAX; i++) fact[i] = (fact[i - 1] * i) % 1000000007;
    invFact[MAX - 1] = modInverse(fact[MAX - 1]);
    for (int i = MAX - 2; i >= 0; i--) invFact[i] = (invFact[i + 1] * (i + 1)) % 1000000007;
}

long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return (((fact[n] * invFact[r]) % 1000000007) * invFact[n - r]) % 1000000007;
}

void solve() {
    int n, k;
    cin >> n >> k;
    
    // Catalan number C_n = (1/(n+1)) * nCr(2n, n)
    long long Cn = (nCr(2 * n, n) * modInverse(n + 1)) % 1000000007;
    
    // Result is C_n * nCr(n, k)
    long long ans = (Cn * nCr(n, k)) % 1000000007;
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    precompute();
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}