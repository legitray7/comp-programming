#include <bits/stdc++.h>
using namespace std;
#if __has_include(<atcoder/all>)
#include <atcoder/all>
using namespace atcoder;
#endif
#define endl "\n"
#define REP(i,b) for(int i=0;i<b;i++)
#define IREP(i,b) for(int i=0;i<=b;i++)
#define rep(i,a,b) for(int i= a;i<b;i++)
#define irep(i,a,b) for(int i= a;i<=b;i++)
#define rrep(i,a,b) for(int i= a;i>=b;i--) 
#define fore(i,a) for(auto &i:a)
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define pb push_back
#define fi first
#define se second
#define be begin
#define en end
#define vec vector
#define rever(vec) reverse(vec.begin(), vec.end())
using str = string;
using ull = unsigned long long;
using ll = long long;
using ld = long double;
using P = pair<int,int>;
using Graph = vector<vector<int>>;
using Grid = vector<vector<char>>;
bool Yes(){cout<<"Yes"<<endl;return 0;}
bool No(){cout<<"No"<<endl;return 0;}
bool YES(){cout<<"YES"<<endl;return 0;}
bool NO(){cout<<"NO"<<endl;return 0;}
void Yes(bool a){cout<<(a?"Yes":"No")<<endl;}
template<class T> using vv = vec<vec<T>>;
using vi=vec<int>; using vvi=vv<int>; using vvvi = vv<vi>;
using vl=vec<ll>; using vvl=vv<ll>; using vvvl=vv<vl>;
using vc=vec<char>; using vvc=vv<char>; using vvvc=vv<vc>;
using vb=vec<bool>; using vvb=vv<bool>;
#pragma GCC optimize ("-O3")
//string biga = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
//string smaa = "abcdefghijklmnopqrstuvwxyz";

// 4近傍、上下左右
//const int dy[4] = {-1,1,0,0};
//const int dx[4] = {0,0,-1,1};

// 8方向 左上, 上, 右上, 右, 右下, 下, 左下, 左
//const int dy[8] = {-1,-1,-1,0,1,1,1,0};
//const int dx[8] = {-1,0,1,1,1,0,-1,-1};

const long long INF = 1LL << 60; //ll
const int INF2 = 1<<29; //int
template<class T>void vcin(vector<T> &n){for(int i=0;i<int(n.size());i++) cin>>n[i];}
template<class T,class K>void vcin(vector<T> &n,vector<K> &m){for(int i=0;i<int(n.size());i++) cin>>n[i]>>m[i];}
template<class T>void vcin(vector<vector<T>> &n){for(int i=0;i<int(n.size());i++){for(int j=0;j<int(n[i].size());j++){cin>>n[i][j];}}}
template<class T>void vcout(vector<T> &n){for(int i=0;i<int(n.size());i++){cout<<n[i]<<" ";}cout<<endl;}
template<class T>void vcout(vector<vector<T>> &n){for(int i=0;i<int(n.size());i++){for(int j=0;j<int(n[i].size());j++){cout<<n[i][j]<<" ";}cout<<endl;}cout<<endl;}
template<class T> inline bool chmax(T& a, T b) { if (a < b) { a = b; return 1; } return 0; }
template<class T> inline bool chmin(T& a, T b) { if (a > b) { a = b; return 1; } return 0; }
template <class T> T div_floor(T a,T b){if(b<0)a=-a,b=-b;return a>=0 ? a/b:(a+1)/b-1;}
template <class T> T div_ceil(T a,T b){if(b<0)a=-a,b=-b;return a>0 ? (a-1)/b+1:a/b;}
/*
ifstream in("0000.txt");
cin.rdbuf(in.rdbuf());
freopen("abcd_0000.txt", "w", stdout);
*/
//cin.tie(0)->sync_with_stdio(0);


void cincout(){
    ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    cout << fixed << setprecision(15);
}

void solve()   
{  
    int n,m;
    cin>>n>>m;
    vec<pair<int,int>> path(m);
    rep(i,0,m){
        int a,b;
        cin>>a>>b;
        a--;b--;
        path[i]={a,b};
    }
    Graph g(n);
    fore(p,path)g[p.fi].pb(p.se);

    int ret=0;
    vec<bool> visited(n,false);
    auto dfs=[&](auto &dfs,int v,vec<bool> &visited)->void{
        ret++;
        visited[v]=true;
        fore(nv,g[v]){
            if(!visited[nv])dfs(dfs,nv,visited);
        }
    };

    rep(i,0,n){
        vec<bool> tmp=visited;
        dfs(dfs,i,tmp);
    }
    cout<<ret<<"\n";
}

int main() {
    cincout();
    int t;
    //cin>>t;
    t=1;
    for(;t--;)solve();
    return 0;
}