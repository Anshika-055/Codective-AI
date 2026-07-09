class Solution {
public:
    void dfs(unordered_map<string,vector<pair<string,double>>>& mp,const string& curr,unordered_map<string,double>& best,double value)
    {
        if(best.count(curr)&&best[curr]>=value) return;

        best[curr]=value;
        if(!mp.count(curr)) return;

        for (auto& [next, rate] : mp[curr]) {
            dfs(mp,next, best, value * rate);
        }
    }
    double maxAmount(string initialCurrency, vector<vector<string>>& pairs1, vector<double>& rates1, vector<vector<string>>& pairs2, vector<double>& rates2) {
        unordered_map<string,vector<pair<string,double>>> g1,g2;

        for(int i=0;i<pairs1.size();i++)
        {
            auto& a = pairs1[i][0];
            auto& b = pairs1[i][1];
            double r = rates1[i];
            g1[a].push_back({b, r});
            g1[b].push_back({a, 1.0 / r});
        }

        for(int i=0;i<pairs2.size();i++)
        {
            auto& a = pairs2[i][0];
            auto& b = pairs2[i][1];
            double r = rates2[i];
            g2[a].push_back({b, r});
            g2[b].push_back({a, 1.0 / r});
        }
        
        unordered_map<string,double> best1;
        dfs(g1,initialCurrency,best1,1.0);
        double ans = 1.0;

        for (auto& [currency, amount] : best1) {
            unordered_map<string,double> day2Best;
            dfs(g2, currency, day2Best, amount);
            if (day2Best.count(initialCurrency)) {
                ans = max(ans, day2Best[initialCurrency]);
            }
        }

        return ans;
    }
};