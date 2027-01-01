#include "header.hpp"
// https://atcoder.jp/contests/abc222/submissions/81776831
// https://atcoder.jp/contests/abc160/submissions/81776877
// https://atcoder.jp/contests/dp/submissions/81776898
// https://atcoder.jp/contests/abc428/submissions/81776916
//
// T op(T a,T b): add_eがされた状態のdpをmergeする
// T add_v(int v,T a): opでmergeされた結果に対して、部分木の根を追加する。
// T add_e(int i,T a): 部分木のdpの結果にたいして、辺iを辿る
// T id(): opに対する単位元であり、add_vすると、1頂点の部分木の答えになる。
//
// 備考
// https://atcoder.jp/contests/abc348/submissions/81778547 の、GCCのバグ由来らしき謎のCE回避のため、L25~L28でラムダ関数を再生成。

struct RerootingDP{
	int n;
	int cnt_e;
	vector<vector<pair<int,int>>> g;
	RerootingDP(int n):n(n),cnt_e(0),g(n){}
	void add_edge(int u,int v){
		g[u].emplace_back(v,cnt_e);
		g[v].emplace_back(u,cnt_e);
		cnt_e++;
	}
	template<class T>
	vector<T> reroot(auto _op,auto _add_v,auto _add_e,auto _id){
		auto op=[&](const T& a,const T& b)->T{return _op(a,b);};
		auto add_v=[&](int v,const T& a)->T{return _add_v(v,a);};
		auto add_e=[&](int i,const T& a)->T{return _add_e(i,a);};
		auto id=[&]()->T{return _id();};
		vector<T> dp(n,id());
		auto dfs1=[&](auto&& f,int u,int p)->void{
			T cur=id();
			for(auto[v,eid]:g[u])if(v!=p){
				f(f,v,u);
				cur=op(cur,add_e(eid,dp[v]));
			}
			dp[u]=add_v(u,cur);
		};
		dfs1(dfs1,0,-1);
		vector<T> res(n,id());
		auto dfs2=[&](auto&& f,int u,int p,T dp_p)->void{
			vector<T> dat;
			dat.reserve(g[u].size());
			for(auto[v,eid]:g[u]){
				dat.push_back(add_e(eid,v==p?dp_p:dp[v]));
			}
			int d=dat.size();
			vector<T> l(d+1,id()),r(d+1,id());
			rep(i,d)l[i+1]=op(l[i],dat[i]);
			drep(i,d)r[i]=op(dat[i],r[i+1]);
			res[u]=l[d];
			rep(i,d){
				int v=g[u][i].first;
				if(v==p)continue;
				f(f,v,u,add_v(u,op(l[i],r[i+1])));
			}
		};
		dfs2(dfs2,0,-1,id());
		return res;
	}
};

