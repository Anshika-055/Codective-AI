class Solution {
public:
    bool func(vector<int>& nums,long long k)
    {
        long long op=0; 
        for(int i=0;i<nums.size();i++)
            {
                int n= nums[i]; 
                op+= ceil(n/(float)k);
                if(op>k*k) return false; 
            }
        return (op<=k*k) ;
    }
    int minimumK(vector<int>& nums) {
        int n=nums.size();
        
        int h= *max_element(nums.begin(),nums.end()); 
        long long low= 1LL*1, high=1LL*(h+n); 
        long long ans=high; 
        while(low<=high)
            {
                long long mid=low+(high-low)/2; 
                if(func(nums,mid)) {high=mid-1; ans=mid;}
                else low=mid+1;
            }
        return (int)ans; 
    }
};