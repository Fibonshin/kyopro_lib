#include "header.hpp"
// https://yukicoder.me/submissions/1208523
// https://judge.yosupo.jp/submission/427173

struct bit_vector{
	using u64=uint64_t;
	int n;
	vector<u64> a,s;
	bit_vector(){}
	bit_vector(int _n):n((_n+63)/64){
		a.resize(n);
	}
	void set(int i){a[i/64]|=u64(1)<<(i&63);}
	void build(){
		s.resize(n+1);
		rep(i,n)s[i+1]=s[i]+popcount(a[i]);
	}
	int rank(int i){return s[i/64]+popcount(a[i/64]&((u64(1)<<(i&63))-1));}
};
template<typename T>
struct WaveletMatrix{
	int n,h;
	vector<T> vals;
	vector<bit_vector> dat;
	WaveletMatrix(const vector<T>&a){
		n=a.size();
		vals=a;
		sort(vals.begin(),vals.end());
		vals.erase(unique(vals.begin(),vals.end()),vals.end());
		vector<int> ca(n);
		rep(i,n)ca[i]=lower_bound(vals.begin(),vals.end(),a[i])-vals.begin();
		h=0;
		while((1<<h)<vals.size())h++;
		dat.assign(h,n);
		drep(i,h){
			vector<int> l,r;
			rep(j,n){
				if(ca[j]&1<<i){
					dat[i].set(j);
					r.push_back(ca[j]);
				}else l.push_back(ca[j]);
			}
			dat[i].build();
			ca=l;
			ca.insert(ca.end(),r.begin(),r.end());
		}
	}
	T get_kth(int l,int r,int k){
		assert(0<=l && l<r && r<=n);
		assert(0<=k && k<r-l);
		int res=0;
		drep(i,h){
			int a0=l-dat[i].rank(l),b0=r-dat[i].rank(r);
			int a1=dat[i].rank(l),b1=dat[i].rank(r);
			int c0=n-dat[i].rank(n);
			if(k>=b0-a0){
				k-=b0-a0;
				res+=1<<i;
				l=c0+a1,r=c0+b1;
			}else{
				l=a0,r=b0;
			}
		}
		return vals[res];
	}
	int range_freq(int l,int r,T upper){
		assert(0<=l && l<r && r<=n);
		int res=0;
		int up=lower_bound(vals.begin(),vals.end(),upper)-vals.begin();
		if(up==vals.size())return r-l;
		drep(i,h){
			int a0=l-dat[i].rank(l),b0=r-dat[i].rank(r);
			int a1=dat[i].rank(l),b1=dat[i].rank(r);
			int c0=n-dat[i].rank(n);
			if(up&1<<i){
				res+=b0-a0;
				l=c0+a1,r=c0+b1;
			}else{
				l=a0,r=b0;
			}
		}
		return res;
	}
	int range_freq(int l,int r,T lower,T upper){
		return range_freq(l,r,upper)-range_freq(l,r,lower);
	}
	T prev_value(int l,int r,T upper){
		int cnt=range_freq(l,r,upper);
		return cnt==0?T(-1):get_kth(l,r,cnt-1);
	}
	T next_value(int l,int r,T lower){
		int cnt=range_freq(l,r,lower);
		return cnt==r-l?T(-1):get_kth(l,r,cnt);
	}
};
