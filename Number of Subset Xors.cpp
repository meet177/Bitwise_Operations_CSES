/**
 *    author:  Meet
 *    created: 09.08.2026 22:47:44
**/
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;
template <typename T>
using ordered_set = tree<T,null_type,less<T>,rb_tree_tag,tree_order_statistics_node_update>;
// order_of_key(k) : no. of elements < k
// *find_by_order(i) : value at index i (0-based)

#define ll long long int
const ll INF = 4e18;
const ll M = 1e9 + 7;
//const ll M = 998244353;
#define PI acos(-1)

#define whole(x) (x).begin(), (x).end()

#define yes cout << "YES\n"
#define no cout << "NO\n"

const ll d = 31;
ll basis[d];
ll sz;

void insertVector(ll mask) {
    for(ll i=d-1; i>=0; --i) {
        if((mask >> i) & 1) {
            if(!basis[i]) {
                ++sz;
                basis[i] = mask;
                return;
            }
            mask ^= basis[i];
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    ll n;
    cin >> n;

    sz = 0;

    for(ll i=0; i<n; ++i) {
        ll num;
        cin >> num;

        insertVector(num);
    }

    ll ans = 1LL << sz;

    cout << ans << "\n";
    return 0;
}