/**
 *    author:  Meet
 *    created: 12.08.2026 23:43:38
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
    
    ll n,k;
    cin >> n >> k;

    vector<ll> arr(n), dp(n);

    for(ll i=0; i<n; ++i) {
        cin >> arr[i];
        dp[i] = arr[i];
    }

    ll x = n - k;
    //so here the remaining rows are fixed because we have to find for particular row
    //so if we do the same stuff of finding subsets and then using shifted indices for each index of the kth row it would be O(n^2) so for optimising what we do is again use some kind of SOS dp here, what we do is basically for each bit of the x which is remaining rows which is n - k, if the bit is on then we just add the contribution of i + (1 << b) to the ith column so basically when we come at any bit i we will have already processed the all the lower bits and all the indices will be having the configuration wrt what already processed so when this bit is on we just propogate the contribution

    //for example
    //x = 13 (1101)
    //bit=0 (on), dp[i] = a[i] ^ a[i+1]
    //bit=1 (off) nothing happens
    //bit=2 (on), dp[i] ^= dp[i + 2^2(4)] = a[i]^a[i+1]^a[i+4]^a[i+5]
    //bit=4 (on), dp[i] ^= dp[i + 2^3(8)] = a[i]^a[i+1]^a[i+4]^a[i+5]^a[i+8]^a[i+9]^a[i+12]^a[i+13]
    //so basically we are doing it cyclically like after i bits are processed there will be 2^i subsets processed in the each of the ith column
    ll b = __lg(x) + 1;
    for(ll bit=0; bit<b; ++bit) {
        if((x >> bit) & 1) {
            for(ll i=0; i + (1LL<<bit) < n; ++i) {
                dp[i] ^= dp[i + (1LL << bit)];
            }
        }
    }

    for(ll i=0; i<k; ++i) cout << dp[i] << " ";
    cout << "\n";
    return 0;
}