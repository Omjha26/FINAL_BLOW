#include <bits/stdc++.h>

using namespace std;
using v = vector<int>;
using vv = vector<vector<int>>;
using ll = long long;
using vll = vector<ll>;
using ii = pair<ll,ll>;
using vp = vector<ii>;


#define PI (acos(-1.0))
#define scan vll a(n);rep(i,n){cin>>a[i];}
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

int p[200002];
int sz[200002];
int experience[200002];

int dsu_find(int a){
    if(p[a] == a){
        return a;
    }
    int old_parent = p[a];
    p[a] = dsu_find(p[a]);
    if (old_parent != p[a]) {
        experience[a] += experience[old_parent];
    }
    return p[a] ;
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

    p[pb] = pa;
    sz[pa] += sz[pb];

    // main game is over here when the new node arrives we create off set!
    // we create negative effect of the new node which comes , how? simply substract the experience of a from the node by it's parent node
    // what it does? it's quite simple whatever experience the leader had shouldnt be there in the node being added right?
    // therefore simply reduce it by that number ie. (experience of junior - experience of leader) = negative effect 
    // for example if the leader has 100 of experience and the junior has 50 of experience then simply do 50 - 100
    // now where does this comes in use? for example you're asked to get the experience of junior right?
    // we go inside and return the leader's experience with a little tweak , go inside find function of that set , now take this juniors experience and just add it to the 
    // leader's experience and hence we'll get -50 + 100 = 50! there for giving the output and the resultant.
    experience[pb] -= experience[pa];
}


void solve(){
    int n , m;
    cin>>n>>m;

    for(int i = 1 ; i <= n ; i++){
        p[i] = i;
        sz[i] = 1;
        experience[i] = 0;
    }

    for(int i = 0 ; i < m ; i++){
        string s;
        cin>>s;
        if(s == "join"){
            int a , b;
            cin>>a>>b;

            dsu_union(a , b);
        }
        else if(s == "add"){
            int a , b;
            cin>>a>>b;
            int root = dsu_find(a);
            experience[root] += b;
        }else {
            int a;
            cin >> a;
            int root = dsu_find(a);
            
            if (a == root) {
                cout << experience[a] << endl;
            } else {
                cout << experience[a] + experience[root] << endl;
            }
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
