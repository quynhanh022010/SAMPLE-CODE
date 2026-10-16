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

const int N = 1e5 + 5;
int n;
pll a[N];

ll Cross(pll A, pll B, pll C) {
    ll f1 = (B.fi - A.fi), s1 = (B.se - A.se);
    ll f2 = (C.fi - A.fi), s2 = (C.se - A.se);
    return f1 * s2 - f2 * s1;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    cin >> n;
    fors(i, 1, n, 1) cin >> a[i].fi >> a[i].se;

    sort(full(a, n));
    vector<pll> v;

    fors(i, 1, n, 1) {
        if (sz(v) < 2) v.pub(a[i]);
        else {
			pll cur = a[i];
            while(sz(v) >= 2) {
                pll fir = v[sz(v)-1];
                pll sec = v[sz(v)-2];

                if (Cross(sec, fir, cur) == 0) {
                    v.pob();
                    v.pub(cur);
                    break;
                } else if (Cross(sec, fir, cur) > 0) {
                    v.pub(cur);
                    break;
                } else v.pob();
            }

            if (sz(v) < 2) v.pub(cur);
        }
    }

    vector<pll> vt;
    ford(i, n, 1, 1) {
        if (sz(vt) < 2) vt.pub(a[i]);
        else {
			pll cur = a[i];
            while(sz(vt) >= 2) {
                pll fir = vt[sz(vt)-1];
                pll sec = vt[sz(vt)-2];

                if (Cross(sec, fir, cur) == 0) {
                    vt.pob();
                    vt.pub(cur);
                    break;
                } else if (Cross(sec, fir, cur) > 0) {
                    vt.pub(cur);
                    break;
                } else vt.pob();
            }

            if (sz(vt) < 2) vt.pub(cur);
        }
    }

    v.pob();
    vt.pob();

    cout << sz(v) + sz(vt) << '\n';

    for (auto p : v) cout << p.fi << ' ' << p.se << '\n';
    for (auto p : vt) cout << p.fi << ' ' << p.se << '\n';
}
