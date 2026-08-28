/**
 *    author:  Meet
 *    created: 12.08.2026 21:22:18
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

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    ll n;
    cin >> n;

    vector<ll> arr(n);
    for(ll i=0; i<n; ++i) cin >> arr[i];

    //dp[mask] denotes the xor of all elements which are at position which is subset of mask
    vector<ll> dp(n, 0);
    for(ll i=0; i<n; ++i) dp[i] = arr[i];

    ll b = __lg(n) + 1;
    for(ll i=0; i<b; ++i) {
        for(ll mask=0; mask<n; ++mask) {
            if((mask >> i) & 1) {
                dp[mask] ^= dp[mask ^ (1LL << i)];
            }
        }
    }

    //so basically the first element of each row will be dp[row] itself because from the row there are exactly row rows left below and from the previous question we have derived the answer for the remaining rows are just xor of all subsets of that remaining row number which is here defined by dp[row]
    for(ll mask=0; mask<n; ++mask) cout << dp[mask] << " ";
    cout << "\n";

    //so what we have learned is basically in the peak question we want just the subset xor of one element so we just iterated through it and got the solution in O(n) but here we want that same thing for n elements so doing the same thing would be O(n^2) so here comes the use of SOS dp (sum over subset) which allows us to propogate contributions without overcounting (remember the trie structure of propogating)
    return 0;
}