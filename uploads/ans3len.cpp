#include <bits/stdc++.h>
using namespace std;

int main() {
	// your code goes here
    int T; 
    cin>>T; 
    while(T--)
    {
        int N,M; 
        cin>>N>>M; 
        vector<int> A(N), B(M); 
        for(int i=0;i<N;i++)
        {
            cin>>A[i]; 
        }
        for(int i=0;i<M;i++)
        {
            cin>>B[i];
        }
        int cnt=0; 
        for(int i=0;i<N;i++)
        {
            for(int j=0;j<M;j++)
            {
                if(A[i]>B[j]) cnt++; 
            }
        }
        cout<<cnt<<endl; 
    }
}
