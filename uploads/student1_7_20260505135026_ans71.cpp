class Solution {
public:
    int l1,l2,l3;
    int dp[101][101][201];
    bool f(int i,int j,int k,string &s1,string &s2,string &s3)
    {
        if(i==l1&&j==l2&&k==l3)
        return true;

        if(k>=l3)
        return false;

        if(dp[i][j][k]!=-1)
        return dp[i][j][k];

        bool res=false;

        if(s1[i]==s3[k])
        res=f(i+1,j,k+1,s1,s2,s3);

        if(res)
        return dp[i][j][k]=true;

        if(s2[j]==s3[k])
        res=f(i,j+1,k+1,s1,s2,s3);

        return dp[i][j][k]=res;
    }
    bool isInterleave(string s1, string s2, string s3) {
        l1=s1.length();
        l2=s2.length();
        l3=s3.length();
        memset(dp,-1,sizeof(dp));
        return f(0,0,0,s1,s2,s3);
    }
};