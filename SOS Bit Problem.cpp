/**
 *    author:  Meet
 *    created: 12.08.2026 19:16:35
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

//sub[mask] denotes the number of elements from the array which are subset of the mask
//super[mask] denotes the number of elements from the array which are superset of the mask
ll sub[full + 1], super[full + 1];

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
   
    ll n;
    cin >> n;

    vector<ll> arr(n);
    for(ll i=0; i<n; ++i) {
        cin >> arr[i];
        ++sub[arr[i]];
        ++super[arr[i]];
    }

    //for subset of the mask what we do is propagate the contribution of zero to 1
    //for superset of the mask what we do is propagate the contribution of 1 to zero
    //means if this mask has a bit 1 then we add corresponding bit as 0s contribution to it
    //we do it level wise (bit wise) once a bit is either changed or not it will no longer have the authority to change itself
    //so remember the trie model of sos dp we are going level wise which is basically bit wise then only we are removing the double counting

    //it is basically we are propagating a single bit's thing so we just have to worry about single bits rather than all the bits of the mask, 
    //example 1010
    //we add 1000's contribution to 1010 now any super set of the 1010 let's say 1110 will be handled by this 1010's dp we no longer depend on the 1000's dp for 1110

    for(ll i=0; i<b; ++i) {
        for(ll mask=0; mask<=full; ++mask) {
            //if mask has bit 1 then propagate the contribution of 0 to that mask
            if((mask >> i) & 1) {
                sub[mask] += sub[mask ^ (1LL << i)];
            }
            //if mask has bit 0 then propagate the contribution of 1 to that mask
            else {
                super[mask] += super[mask | (1LL << i)];
            }
        }
    }

    for(ll i=0; i<n; ++i) {
        ll mask = arr[i];
        ll cnt1 = sub[mask], cnt2 = super[mask];
        //what are we doing here is basically we have to find number of elements y which has x & y != 0, so we rather count the number of elements y which has x & y == 0
        //how we do it is basically we just flip all the bits of our mask using full ^ mask now all the ones of mask will be zero currently, and all the zeroes of the mask will be one currently so all the elements which are subset of this (full ^ mask) will have no bit common with mask so it will give x & y = 0, for x & y != 0 we just do n - cnt
        ll cnt3 = n - sub[full ^ mask];
        cout << cnt1 << " " << cnt2 << " " << cnt3 << "\n";
    }
    return 0;
}