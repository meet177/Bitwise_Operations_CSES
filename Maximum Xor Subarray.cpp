/**
 *    author:  Meet
 *    created: 09.08.2026 17:12:21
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

struct TrieNode {
    TrieNode* children[2]; //{0, 1} binary trie
    TrieNode() {
        children[0] = children[1] = nullptr;
    }
};

TrieNode* root;

void insertTrie(ll num) {
    TrieNode* curr = root;
    for(ll b=30; b>=0; --b) {
        ll state = (num >> b) & 1;
        if(curr->children[state] == nullptr) {
            curr->children[state] = new TrieNode();
        }
        curr = curr->children[state];
    }
}

ll findMax(ll pf) {
    //for this pf i need to find some previous pf which can yield best xor
    ll ans = 0;
    TrieNode* curr = root;
    for(ll b=30; b>=0; --b) {
        ll state = (pf >> b) & 1;
        ll oppState = 1 - state;
        if(curr->children[oppState] == nullptr) {
            curr = curr->children[state];
        }else {
            curr = curr->children[oppState];
            ans |= (1LL << b);
        }
    }

    return ans;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    ll n;
    cin >> n;

    root = new TrieNode();

    ll ans = 0;
    ll pf = 0;

    insertTrie(pf);

    //xor of subarry [i..j] is just pf[j] ^ pf[i-1] so we just need to find some i for which this thing can be best of all 
    //if we check for everyone it would be O(n^2) so the thing is to just keep a trie which is holding every number in bitwise fashion which is stored till now and then go from msb to lsb of the curr pf and try to find the oppBit for this bit if it exist go into that branch and also include it into our answer otherwise just go into the bit without adding anything

    for(ll i=0; i<n; ++i) {
        ll num;
        cin >> num;

        pf ^= num;
        
        ans = max(ans, findMax(pf));

        insertTrie(pf);
    }

    cout << ans << "\n";
    return 0;
}