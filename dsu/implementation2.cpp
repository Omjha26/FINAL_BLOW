#include <bits/stdc++.h>

using namespace std;
using v = vector<int>;
using vv = vector<vector<int>>;
using ll = long long;
using vll = vector<ll>;
using ii = pair<ll,ll>;
using vp = vector<ii>;


#define PI (acos(-1.0))

#define endl '\n'
#define cn long long n ; cin>> n;
#define rep(i,x) for(int i = 0; i<x ; i++)
#define pb push_back
#define MOD 1000000007
#define asort(a) sort(a,a+n)
#define dsort(a) sort(a,a+n,greater<int>())
#define tt int t; cin >> t; while (t--)
#define pc cout << "Case " << i++ << ": "
#define YES cout<<"YES\n";
#define NO cout<<"NO\n";
#define take_str string s; cin>>s


// ------------------ Math Utilities ------------------
ll floor_div(ll a, ll b) {
    if (b == 0) throw std::invalid_argument("Division by zero");
    ll res = a / b;
    if ((a ^ b) < 0 && a % b != 0) res--;
    return res;
}

ll ceil_div(ll a, ll b) {
    if (b == 0) throw std::invalid_argument("Division by zero");
    ll res = a / b;
    if ((a ^ b) > 0 && a % b != 0) res++;
    return res;
}

//---------- Sieve of Eratosthenes ---------------
vector <int> sieve(int n){
    vector<int> s(n+1,1);
    for(int i = 2 ; i <= sqrt(n) ; i++){
        if(s[i] == 0) continue;
        if(s[i] == 1){
            for(int j = i * i ; j <= n ; j += i){
                s[j] = 0;
            }
        }
    }
    vector<int> ans;
    for(int i = 2 ; i <= n ; i++){
        if(s[i] == 1 && i != 0 && i != 1){
            ans.push_back(i);
        }
    }
    return ans;
}

// check if the number is prime
bool isPrime(int n) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for(ll i = 2 ; i * i < n ; i++){
        if(n % i == 0) return false;
    }
    return true;
}

vector <vector<int>> countdivisors(int n){
    vector <vector<int>> divisors(n+1);
    for(int i = 1 ; i <= n ; i++){
        for(int j = i ; j <= n ; j += i){
            divisors[j].push_back(i);
        }
    }
    return divisors;
}

// to check if the number is a perfect square or not
bool isPerfectSquare(ll n) {
    if(n < 0) return false;
    if(n == 0 || n == 1) return true;

    ll low = 0 , high = n;

    while(low <= high){
        ll mid = low + (high - low) / 2;
        ll sq = mid * mid;

        if(sq == n){
            return true;
        }
        if(sq < n){
            low = mid + 1;
        }
        else{
            high = mid - 1;
        }
    }
    return false;
}

long long binpow(long long a, long long b, long long m) {
    a %= m;
    long long res = 1;
    while (b > 0) {
        if (b & 1) res = (res * a) % m;
        a = (a * a) % m;
        b >>= 1;
    }
    return res;
}

ll inverse(ll x){
    return binpow(x , MOD - 2 , MOD);
}

int p[500005];
int sz[500005];
int mnm[500005];
int mxm[500005];

int dsu_find(int a){
    return p[a] == a ? a : p[a] = dsu_find(p[a]);
}

void dsu_union(int a , int b){
    int pa = dsu_find(a);
    int pb = dsu_find(b);
    if(pa == pb){
        return;
    }

    int sza = sz[pa];
    int szb = sz[pb];

    if(sza < szb){
        swap(pa , pb);
    }

    // before attaching update min and max as after that parents will become same for each
    mnm[pa] = min(mnm[pa] , mnm[pb]);
    mxm[pa] = max(mxm[pa] , mxm[pb]);

    //parent of b(smaller tree)  becomes parent of a(larger tree).
    // cout<<p[a]<<" "<<p[b]<<endl;
    // cout<<"changes to\n";
    p[pb] = pa;
    // cout<<p[a]<<" "<<p[b]<<endl;

    //size of smaller tree gets added to the larger tree.
    // cout<<"size of a & size of b respectively :- "<<sz[pa]<<" "<<sz[pb]<<endl<<"Now the total Larger set becomes \n";
    sz[pa] += sz[pb];
    // cout<<sz[pa]<<" "<<endl;
    
}

void solve(){
    int n , m;
    cin>>n>>m;

    for(int i = 1 ; i <= n ; i++){
        p[i] = i;
        sz[i] = 1;
        mnm[i] = i;
        mxm[i] = i;
    }
    

    for(int i = 0 ; i < m ; i++){
        string s ;cin>>s;

        if(s == "union"){
            int a , b;
            cin>>a>>b;
            dsu_union(a,b);
        }else{
            int a;
            cin>>a;
            int root = dsu_find(a);
            cout << mnm[root] << " " << mxm[root] << " " << sz[root] << endl;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    
    solve();
    
    return 0;
}
