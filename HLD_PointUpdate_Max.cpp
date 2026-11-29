#include<bits/stdc++.h>
#define fors(i, a, b, c) for (int i=(a); i<=(b); i+=(c))
#define ford(i, a, b, c) for (int i=(a); i>=(b); i-=(c))
#define pub push_back
#define pob pop_back
#define fi first
#define se second
#define all(a) (a).begin(), (a).end()
#define sz(a) (int) (a).size()
#define full(a, sz) a + 1, a + 1 + sz
#define int long long
using namespace std;
typedef long long ll;
typedef long double ld;
typedef string str;
typedef vector<int> vii;
typedef pair<int,int> pii;

const int N = 1e5 + 5;
const int INF = 1e18;
int n, c[N], q, cnt, st[4*N];
int pa[N], depth[N], heavy[N], sz[N], head[N], pos[N], base[N];
vector<int> a[N];

void dfs1(int u, int p) {
    pa[u] = p; sz[u] = 1;
    depth[u] = depth[p] + 1;
    heavy[u] = 0;

    for (int v : a[u]) {
        if (v == p) continue;
        dfs1(v, u);

        sz[u] += sz[v];
        if (sz[v] > sz[heavy[u]]) heavy[u] = v;
    }
}

void dfs2(int u, int h) {
    head[u] = h, pos[u] = ++cnt, base[cnt] = c[u];

    if (heavy[u]) dfs2(heavy[u], h);

    for (int v : a[u]) {
        if (v == pa[u] || v == heavy[u]) continue;
        dfs2(v, v);
    }
}

struct SegmentTree {
    void build(int id, int l, int r) {
        if (l == r) {
            st[id] = base[l];
            return;
        }

        int mid = (l + r) / 2;
        build(id * 2, l, mid);
        build(id * 2 + 1, mid + 1, r);

        st[id] = max(st[id * 2], st[id * 2 + 1]);
    }

    void update(int id, int l, int r, int po, int val) {
        if (l == r) {
            st[id] = val;
            return;
        }

        int mid = (l + r) / 2;
        if (po <= mid) update(id * 2, l, mid, po, val);
        else update(id * 2 + 1, mid + 1, r, po, val);

        st[id] = max(st[id * 2], st[id * 2 + 1]);
    }

    int get(int id, int l, int r, int u, int v) {
        if (v < l || u > r) return -INF;
        if (u <= l && v >= r) return st[id];

        int mid = (l + r) / 2;
        int left = get(id * 2, l, mid, u, v);
        int right = get(id * 2 + 1, mid + 1, r, u, v);

        return max(left, right);
    }

    int query(int u, int v) {
        int res = -INF;

        while(head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) swap(u, v);
            res = max(res, get(1, 1, n, pos[head[u]], pos[u]));
            u = pa[head[u]];
        }

        if (depth[u] < depth[v]) swap(u, v);
        res = max(res, get(1, 1, n, pos[v], pos[u]));
        return res;
    }
} stree;

signed main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    cin >> n >> q;
    fors(i, 1, n, 1) cin >> c[i];
    fors(i, 1, n-1, 1) {
        int u, v; cin >> u >> v;
        a[u].pub(v);
        a[v].pub(u);
    }

    dfs1(1, 0);
    dfs2(1, 1);
    stree.build(1, 1, n);

    while(q--) {
        int t, u, v;
        cin >> t >> u >> v;
        if (t == 1) c[u] = v, stree.update(1, 1, n, pos[u], v);
        else cout << stree.query(u, v) << '\n';
    }
}
