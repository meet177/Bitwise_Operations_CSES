/**
 *    author:  Meet
 *    created: 10.08.2026 18:20:21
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

ll kthSmallest(ll k) {
    ll used = 0;
    ll number = 0;
    for(ll i=d-1; i>=0; --i) {
        if(!basis[i]) continue;
        ll part = 1LL << (sz - used - 1);
        if(k > part) {
            if(!((number >> i) & 1)) number ^= basis[i];
            k -= part;
        }else {
            if((number >> i) & 1) number ^= basis[i];
        }
        ++used; 
    }

    return number;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    sz = 0;

    ll n,k;
    cin >> n >> k;

    for(ll i=0; i<n; ++i) {
        ll num;
        cin >> num;
        insertVector(num);
    }

    ll r = sz;
    //r is the rank of the xor basis 
    //now for every distinct xor we have only one independent choice from the basis vectors but there are (n - r) dependent vectors where we can individually choose to take it or not so every distinct xor will appear exactly 2^(n - r) times
    ll same = 1LL << (n - r);

    ll i = 1;
    ll cnt = 0; 
    while(cnt < k) {
        //ith smallest
        ll number = kthSmallest(i);
        //this number will appear 2^(n - r) number of times
        for(ll j=0; j<same && cnt<k; ++j) {
            cout << number << " ";
            ++cnt;
        }
        ++i;
    }

    cout << "\n";
    return 0;
}