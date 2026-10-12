#include<bits/stdc++.h>
#define fors(i, a, b, c) for (int i=(a); i<=(b); i+=(c))
#define ford(i, a, b, c) for (int i=(a); i>=(b); i-=(c))
#define pub push_back
#define pob pop_back
#define fi first
#define se second
#define all(a) (a).begin(), (a).end()
#define full(a, sz) a + 1, a + 1 + sz
#define sz(a) (int) (a).size()
using namespace std;
typedef long long ll;
typedef long double ld;
typedef string str;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;

const int N = 1e6 + 5;
const ll base = 311;
const ll MOD = 1e9 + 7;
str a, b;
int n, m;
ll power[N], hashA[N], hshB;

void build() {
    power[0] = 1;
    fors(i, 1, n, 1) power[i] = power[i-1] * base % MOD;

    fors(i, 1, n, 1) hashA[i] = (hashA[i-1] * base + (a[i] - 'a' + 1)) % MOD;
    fors(i, 1, m, 1) hshB = (hshB * base + (b[i] - 'a' + 1)) % MOD;
}

ll get(int i, int j) {return (hashA[j] - hashA[i-1] * power[j - i + 1] % MOD + MOD) % MOD;}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    cin >> a >> b;
    n = sz(a), m = sz(b);
    a = " " + a;
    b = " " + b;

    build();

    int cnt = 0;
    fors(i, 1, n - m + 1, 1) {
        ll x = get(i, i + m - 1);
        if (x == hshB) cnt++;
    }

    cout << cnt;
}
