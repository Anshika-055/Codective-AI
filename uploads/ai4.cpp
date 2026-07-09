#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    
    void buildGraph(vector<vector<string>>& pairs, vector<double>& rates,
                    unordered_map<string, vector<pair<string,double>>>& graph) {
        
        for(int i = 0; i < pairs.size(); i++) {
            string u = pairs[i][0];
            string v = pairs[i][1];
            double r = rates[i];

            graph[u].push_back({v, r});
            graph[v].push_back({u, 1.0 / r});
        }
    }

    unordered_map<string,double> getMaxAmounts(
        string start,
        unordered_map<string, vector<pair<string,double>>>& graph,
        double initialAmount
    ) {
        unordered_map<string,double> best;
        queue<string> q;

        best[start] = initialAmount;
        q.push(start);

        while(!q.empty()) {
            string curr = q.front();
            q.pop();

            for(auto &nbr : graph[curr]) {
                string next = nbr.first;
                double rate = nbr.second;

                double newAmount = best[curr] * rate;

                if(best.find(next) == best.end() || newAmount > best[next]) {
                    best[next] = newAmount;
                    q.push(next);
                }
            }
        }

        return best;
    }

    double maxAmount(string initialCurrency,
                     vector<vector<string>>& pairs1,
                     vector<double>& rates1,
                     vector<vector<string>>& pairs2,
                     vector<double>& rates2) {
        
        unordered_map<string, vector<pair<string,double>>> graph1, graph2;

        buildGraph(pairs1, rates1, graph1);
        buildGraph(pairs2, rates2, graph2);

        // Day 1: maximum reachable amounts
        unordered_map<string,double> day1 = getMaxAmounts(initialCurrency, graph1, 1.0);

        double ans = 1.0;

        // Day 2: from each reachable currency, maximize back to initialCurrency
        for(auto &entry : day1) {
            string currency = entry.first;
            double amount = entry.second;

            unordered_map<string,double> day2 = getMaxAmounts(currency, graph2, amount);

            if(day2.find(initialCurrency) != day2.end()) {
                ans = max(ans, day2[initialCurrency]);
            }
        }

        return ans;
    }
};