#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin>>n;
    vector<int> cnt(n+1, 0);
    int answer=0;
    for (int i=2; i<=n; i++) {
        if (cnt[i]==0) {
            for (int j=i; j<=n; j+=i)
                cnt[j]++;
        }
        if (cnt[i]==2) answer++;
    }
    cout<<answer<<endl;
    return 0;
}