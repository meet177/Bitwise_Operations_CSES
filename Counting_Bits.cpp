/**
 *    author:  Meet
 *    created: 31.01.2026 11:25:26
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
const ll MINF = -4e18;
const ll M = 1e9 + 7;
//const ll M = 998244353;
const ll M1 = 111053273;
const ll M2 = 4011052531;
#define PI acos(-1)

#define whole(x) (x).begin(), (x).end()

#define yes cout << "YES\n"
#define no cout << "NO\n"
#define minus cout << -1 << "\n"

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    ll n;
    cin >> n;

    ll ans = 0;

    //000
    //001
    //010
    //011
    //100
    //101
    //110
    //111

    //observe the pattern 
    //for ith bit, there is a cycle (2^i times 0 then 2^i times 1)
    //so every cycle contains (2^(i+1)) elements and it contributes (2^i) bits 

    for(ll i=0; i<51; ++i) {
        
        ll cycle_at = (1LL << (i+1));

        ll full_cycles = (n+1) / cycle_at;
        ll rem = (n+1) % cycle_at;

        ll full_cont = full_cycles * (1LL << i);
        ll ext_cont = max(0LL, rem - (1LL << i));

        ans += (full_cont + ext_cont);
    }

    cout << ans << "\n";
    return 0;
}