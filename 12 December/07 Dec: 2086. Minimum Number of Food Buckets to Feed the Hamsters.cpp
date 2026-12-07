class Solution {
public:
    int minimumBuckets(string& hamsters) {
        const int n=hamsters.size();
        if (n==1) return hamsters[0]=='.'?0:-1;// edge case
        int cnt=0, suc=1, lastH=-3;
        for(int i=0; i<n; i++){
            bool isH=hamsters[i]=='H';
            suc=(-isH & (suc+1));
            if (suc>=3) return -1;
            bool shared=isH && lastH==i-2;
            cnt+=isH-shared;
            lastH+=(-(isH & !shared) & (i-lastH));;
        }
        return suc>=2?-1:cnt;
    }
};
