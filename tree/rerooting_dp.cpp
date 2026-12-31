#include "header.hpp"
// https://atcoder.jp/contests/abc160/submissions/81773986
// https://atcoder.jp/contests/dp/submissions/81774513
// https://atcoder.jp/contests/abc428/submissions/81774579
//
// T op(T a,T b): add_eがされた状態のdpをmergeする
// T add_v(int v,T a): opでmergeされた結果に対して、部分木の根を追加する。
// T add_e(int u,int v,T a): 部分木のdpの結果にたいして、辺を辿る
// T id(): opに対する単位元であり、add_vすると、1頂点の部分木の答えになる。

struct RerootingDP{
	int n;
	vector<vector<int>> g;
	RerootingDP(int n):n(n),g(n){}
	void add_edge(int u,int v){
		g[u].push_back(v);
		g[v].push_back(u);
	}
	template<class T>
	vector<T> reroot(auto op,auto add_v,auto add_e,auto id){
		vector<T> dp(n,id());
		auto dfs1=[&](auto&& f,int u,int p)->void{
			T cur=id();
			for(int v:g[u])if(v!=p){
				f(f,v,u);
				cur=op(cur,add_e(u,v,dp[v]));
			}
			dp[u]=add_v(u,cur);
		};
		dfs1(dfs1,0,-1);
		vector<T> res(n,id());
		auto dfs2=[&](auto&& f,int u,int p,T dp_p)->void{
			vector<T> dat;
			dat.reserve(g[u].size());
			for(int v:g[u]){
				dat.push_back(add_e(u,v,v==p?dp_p:dp[v]));
			}
			int d=dat.size();
			vector<T> l(d+1,id()),r(d+1,id());
			rep(i,d)l[i+1]=op(l[i],dat[i]);
			drep(i,d)r[i]=op(dat[i],r[i+1]);
			res[u]=add_v(u,l[d]);
			rep(i,d){
				int v=g[u][i];
				if(v==p)continue;
				f(f,v,u,add_v(u,op(l[i],r[i+1])));
			}
		};
		dfs2(dfs2,0,-1,id());
		return res;
	}
};
