/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    vector<vector<int>> spiralMatrix(int m, int n, ListNode* head) {
        vector<vector<int>> mat(m,vector<int>(n,-1)); 
        int top=0 , bottom = m-1 , left =0, right= n-1;
        while(head)
        {
            for(int i=left;i<=right;i++)
            {
                if(head){
                mat[top][i]=head->val; 
                head=head->next;}
            }
            top++; 
            if(top<=bottom)
            {
                for(int i=top;i<=bottom;i++)
                {
                    if(head){
                    mat[i][right]=head->val; 
                    head=head->next; 
                    }
                }
                right--; 
                
            }
            if(left<=right)
            {
                for(int i=right;i>=left;i--)
                {
                    if(head){
                    mat[bottom][i]= head->val; 
                    head=head->next; }
                }
                bottom--; 
            }
            if(top<=bottom)
            {
                for(int i=bottom;i>=top;i--)
                {
                    if(head){
                    mat[i][left]=head->val; 
                    head=head->next; }
                }
                left++; 
            }

        }
        return mat; 
    }
};