/**
 *    author:  Meet
 *    created: 09.08.2026 20:21:51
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

ll basis[d]; //basis[i] contains the mask of the number which is controlling the bit i

void insertVector(ll mask) {
    for(ll i=d-1; i>=0; --i) {
        //if mask doesn't have bit as one then we don't need to do anything
        if((mask >> i) & 1) {
            //means no one is there to control the ith bit but we have ith bit on in the mask so we will put this mask into our basis
            if(!basis[i]) {
                basis[i] = mask;
                return;
            }else {
                //means someone exist who is controlling the ith bit so just reduce our mask with that controlling number
                mask ^= basis[i]; 
            }
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    ll n;
    cin >> n;
    
    for(ll i=0; i<n; ++i) { 
        ll num;
        cin >> num;

        insertVector(num);
    }

    ll ans = 0;

    for(ll i=d-1; i>=0; --i) {
        //means no one is there in basis who is controlling the ith bit so we don't have any choice
        if(!basis[i]) continue;

        //if ans has already ith bit as 1 then if i include this basis then it will flip the bit and make it to 0 which is not what we wanted
        if((ans >> i) & 1) continue;

        //otherwise we have someone who can give me this bit as on so just take it and go forward
        ans ^= basis[i];
    }

    cout << ans << "\n";
    return 0;
}