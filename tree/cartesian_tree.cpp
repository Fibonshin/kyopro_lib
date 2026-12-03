#include "header.hpp"
// https://judge.yosupo.jp/problem/cartesian_tree
// https://atcoder.jp/contests/abc407/submissions/81242267

template<class T,class Compare=greater<>>
struct CartesianTree{
	int n;
	vector<int> l,r;
	int root;
	CartesianTree(vector<T>&a,Compare comp={}){
		n=a.size();
		l.assign(n,-1);
		r.assign(n,n);
		stack<int> st;
		rep(i,n){
			while(st.size() && comp(a[i],a[st.top()])){
				int j=st.top();
				st.pop();
				l[i]=j;
			}
			if(st.size())r[st.top()]=i;
			st.emplace(i);
		}
		while(!st.empty()){
			root=st.top();
			st.pop();
		}
	}
};

