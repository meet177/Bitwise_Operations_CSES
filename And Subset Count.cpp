/**
 *    author:  Meet
 *    created: 12.08.2026 19:33:45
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

const ll b = 20;
const ll full = (1LL << b) - 1;
//super[mask] denotes the number of elements of the array which are supersets of the mask
//dp[mask] denotes the number of groups which will give and as superset of the mask
ll super[full + 1], dp[full + 1];

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    ll n;
    cin >> n;

    vector<ll> arr(n);
    for(ll i=0; i<n; ++i) {
        cin >> arr[i];
        ++super[arr[i]];
    }

    vector<ll> pow2(n + 1, 0);
    pow2[0] = 1;
    for(ll i=1; i<=n; ++i) pow2[i] = (pow2[i-1] * 2) % M;

    for(ll i=0; i<b; ++i) {
        for(ll mask=0; mask<=full; ++mask) {
            if(!((mask >> i) & 1)) {
                super[mask] += super[mask ^ (1LL << i)];
            }
        }
    }

    for(ll mask=0; mask<=full; ++mask) {
        dp[mask] = (pow2[super[mask]] - 1 + M) % M;
    }

    //now dp[mask] denotes the number of subsets of elements which give and as superset of mask
    //so for getting and as exactly mask we do backward propagate and remove the contribution of the supersets
    //this is called mobius inversion like reduce counting backwards to remove the additional contribution
    for(ll i=0; i<b; ++i) {
        for(ll mask=0; mask<=full; ++mask) {
            if(!((mask >> i) & 1)) {
                dp[mask] = (dp[mask] - dp[mask ^ (1LL << i)] + M) % M;
            }
        }
    }

    //now dp[mask] denotes the number of subsets of elements which give the and as exactly mask
    for(ll k=0; k<=n; ++k) cout << dp[k] << " ";
    cout << "\n";
    return 0; 
}