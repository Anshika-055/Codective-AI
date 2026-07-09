#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>

using namespace std;

class Solution {
public:
    // Helper function to find the max amount of each currency reachable from a starting set
    unordered_map<string, double> getMaxAmounts(string initialCurrency, double initialAmount, 
                                               vector<vector<string>>& pairs, vector<double>& rates) {
        unordered_map<string, double> maxAmount;
        maxAmount[initialCurrency] = initialAmount;

        // Build adjacency list
        unordered_map<string, vector<pair<string, double>>> adj;
        for (int i = 0; i < pairs.size(); ++i) {
            adj[pairs[i][0]].push_back({pairs[i][1], rates[i]});
            adj[pairs[i][1]].push_back({pairs[i][0], 1.0 / rates[i]});
        }

        // BFS to propagate the maximum conversion rate
        queue<string> q;
        q.push(initialCurrency);

        while (!q.empty()) {
            string curr = q.front();
            q.pop();

            for (auto& edge : adj[curr]) {
                string nextStr = edge.first;
                double rate = edge.second;
                if (maxAmount[curr] * rate > maxAmount[nextStr]) {
                    maxAmount[nextStr] = maxAmount[curr] * rate;
                    q.push(nextStr);
                }
            }
        }
        return maxAmount;
    }

    double maxAmount(string initialCurrency, vector<vector<string>>& pairs1, vector<double>& rates1, 
                     vector<vector<string>>& pairs2, vector<double>& rates2) {
        
        // Step 1: Find max amount of all currencies after Day 1
        unordered_map<string, double> day1Results = getMaxAmounts(initialCurrency, 1.0, pairs1, rates1);

        // Step 2: Use Day 1 results as starting points for Day 2
        // We want to return to initialCurrency, so we find max from each Day 1 currency back to initial
        double finalMax = 1.0; 

        // We build the Day 2 graph once
        unordered_map<string, vector<pair<string, double>>> adj2;
        for (int i = 0; i < pairs2.size(); ++i) {
            adj2[pairs2[i][0]].push_back({pairs2[i][1], rates2[i]});
            adj2[pairs2[i][1]].push_back({pairs2[i][0], 1.0 / rates2[i]});
        }

        // Calculate max rates back to initialCurrency using Day 2 pairings
        unordered_map<string, double> day2RatesFromInitial;
        day2RatesFromInitial[initialCurrency] = 1.0;
        queue<string> q;
        q.push(initialCurrency);

        while (!q.empty()) {
            string curr = q.front();
            q.pop();
            for (auto& edge : adj2[curr]) {
                if (day2RatesFromInitial[curr] * edge.second > day2RatesFromInitial[edge.first]) {
                    day2RatesFromInitial[edge.first] = day2RatesFromInitial[curr] * edge.second;
                    q.push(edge.first);
                }
            }
        }

        // Step 3: Compare (Amount held after Day 1) * (Best rate back on Day 2)
        for (auto const& [currency, amount] : day1Results) {
            if (day2RatesFromInitial.count(currency)) {
                // To get back: initial = amountDay1 * (1 / rate_from_initial_to_currency_on_day2)
                // Wait, it's simpler: day2RatesFromInitial[currency] is rate from Initial -> Currency.
                // The rate from Currency -> Initial is 1.0 / day2RatesFromInitial[currency].
                finalMax = max(finalMax, amount * (1.0 / day2RatesFromInitial[currency]));
            }
        }

        return finalMax;
    }
};