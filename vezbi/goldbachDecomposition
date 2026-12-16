#include <bits/stdc++.h>
using namespace std;

int main() {
    int LIMIT = 31623;
    vector<bool> isPrime(LIMIT+1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i=2; i*i <= LIMIT; i++) {
        if (isPrime[i]) {
            for (int j=i*i; j<=LIMIT; j+=i)
                isPrime[j] = false;
        }
    }
    vector<int> primes;
    for (int i=2; i<=LIMIT;i++)
        if (isPrime[i]) primes.push_back(i);

    int T;
    cin>>T;
    while (T--) {
        long long n;
        cin>>n;
        for (int i=0; i<(int)primes.size(); i++) {
            long long p = primes[i];
            long long q = n-p;
            if (p > q) break;
            bool qPrime = (q>=2);
            for (int j=0; j<(int)primes.size(); j++) {
                long long d=primes[j];
                if (d*d>q) break;
                if (q%d==0) {
                    qPrime = false;
                    break;
                }
            }

            if (qPrime) {
                cout<<n<<" = "<<p<<" + "<<q<<endl;
                break;
            }
        }
    }
    return 0;
}