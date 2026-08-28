/**
 *    author:  Meet
 *    created: 12.08.2026 15:46:32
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

    //dp[i][j] = dp[i+1][j] ^ dp[i+1][j+1]
    //dp[i][j] = dp[i+2][j] ^ dp[i+2][j+2]
    //dp[i][j] = dp[i+4][j] ^ dp[i+4][j+4]

    //dp[i][j] = dp[i+2^x][j] ^ dp[i+2^x][j+2^x] for some x >= 0
    //we are finding dp[0][0]

    //we are at row n-1 so we just go through the bitwise expression of (n-1) and when we expand it using the above rule we will see that we just have to xor all the positions which are subsets of the (n-1) and that is the answer
    //for example 7 (111) we will have every element in subset so answer will be xor of all elements
    //for example 6 (110) we will have (110, 100, 010, 000) xor of these four positions 

    ll x = n-1;
    //iterating through subsets of x we do (b-1) for trying the next smaller number and it may make unnecessary bits which are not present in x on so we take and with x so it will just remove it and now b will be a subset of x

    ll ans = arr[0];
    for(ll b=x; b > 0; b = (b - 1) & x) {
        ans ^= arr[b];
    }

    cout << ans << "\n";
    return 0; 
}