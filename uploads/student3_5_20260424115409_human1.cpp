#include <bits/stdc++.h>
using namespace std;
const int c=2000005, mod=1e9+7, inv2=(mod+1)/2;
long long n, k, fakt[c], inv[c], cat[c];
long long alatt(long long a, long long b) {
    if (a<0 || a<b || b<0) return 0;
    return fakt[a]*inv[b]%mod*inv[a-b]%mod;
}
long long oszt(long long a) {
    long long ans=1, p=mod-2;
    while (p) {
        if (p%2) {
            ans=ans*a%mod;
        }
        a=a*a%mod;
        p/=2;
    }
    return ans;
}
long long brute(int n, int k) {
    long long ans=0;
    for (int bal=0; bal<=n; bal++) {
        for (int a=0; a<=k; a++) {
            for (int b=0; b<=k; b++) {
                if (max(a, b)==k) {
                    ans=(ans+cat[bal]*cat[n-bal]%mod*alatt(bal, a)%mod*alatt(n-bal, b)%mod)%mod;
                }
            }
        }
    }
    return ans;
}
long long calc(int n, int k) {
    if (k==-1) return 0;
 
    //return brute(n, k);
 
 
    long long kisa=0, kisb=0, ans=0;
    if (k) {
        kisa=1;
    }
    for (int i=0; i<=k; i++) {
        kisb=(kisb+alatt(n, i))%mod;
    }
    for (int bal=0; bal<=n; bal++) {
 
        long long opt=cat[bal]*cat[n-bal]%mod;
 
        long long a=alatt(bal, k)*kisb%mod;
        long long b=alatt(n-bal, k)*kisa%mod;
 
        //cout << bal << " " << opt << " " << a << " " << b << " " << kisa << " " << kisb << "\n";
 
        ans=(ans+opt*(a+b))%mod;
 
        kisa=(2*kisa+mod-alatt(bal, k-1))%mod;
        kisb=(kisb+alatt(n-bal-1, k))*inv2%mod;
    }
 
    return ans;
}
void solve() {
    cin >> n >> k;
    n--;
    long long sum=(calc(n, k)+calc(n, k-1))%mod;
    //calc(1, 1);
    cout << sum << "\n";
 
}
int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    fakt[0]=1;
    for (int i=1; i<c; i++) fakt[i]=fakt[i-1]*i%mod;
    inv[c-1]=oszt(fakt[c-1]);
    for (int i=c-2; i>=0; i--) inv[i]=inv[i+1]*(i+1)%mod;
    for (int i=0; i<c/2; i++) {
        cat[i]=fakt[2*i]*inv[i]%mod*inv[i+1]%mod;
    }
    /*for (int i=1; i<=20; i++) {
        cout << i << " " << cat[i] << "\n";
    }*/
    int w;
    cin >> w;
    while (w--) {
        solve();
    }
}