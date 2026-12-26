#include "header.hpp"
// https://yukicoder.me/submissions/1208587

template<typename T=ll>
struct CC{
	vector<T> cc;
	bool built;
	CC():built(0){}
	void add(T x){cc.push_back(x);}
	void build(){
		built=1;
		sort(cc.begin(),cc.end());
		cc.erase(unique(cc.begin(),cc.end()),cc.end());
	}
	int operator()(T x){
		if(!built)build();
		return lower_bound(cc.begin(),cc.end(),x)-cc.begin();
	}
	T operator[](int i){
		if(!built)build();
		return cc[i];
	}
	int size(){
		if(!built)build();
		return cc.size();
	}
};
