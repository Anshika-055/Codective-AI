#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>

using namespace std;

class Twitter {
private:
    // Global timestamp to track tweet order
    int timestamp;
    
    // userId -> set of IDs this user is following
    unordered_map<int, unordered_set<int>> following;
    
    // userId -> list of pairs {timestamp, tweetId}
    unordered_map<int, vector<pair<int, int>>> tweets;

public:
    Twitter() {
        timestamp = 0;
    }
    
    void postTweet(int userId, int tweetId) {
        // Store tweet with current global timestamp
        tweets[userId].push_back({timestamp++, tweetId});
    }
    
    vector<int> getNewsFeed(int userId) {
        // Min-heap to store top 10 tweets: {timestamp, tweetId}
        // Using min-heap so we can pop the oldest among the "top" 10
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        // 1. Get tweets from the user themselves
        for (auto& t : tweets[userId]) {
            pq.push(t);
            if (pq.size() > 10) pq.pop();
        }

        // 2. Get tweets from people the user follows
        for (int followeeId : following[userId]) {
            for (auto& t : tweets[followeeId]) {
                pq.push(t);
                if (pq.size() > 10) pq.pop();
            }
        }

        // 3. Extract from heap and reverse to get most recent first
        vector<int> result;
        while (!pq.empty()) {
            result.push_back(pq.top().second);
            pq.pop();
        }
        reverse(result.begin(), result.end());
        return result;
    }
    
    void follow(int followerId, int followeeId) {
        // A user cannot follow themselves
        if (followerId != followeeId) {
            following[followerId].insert(followeeId);
        }
    }
    
    void unfollow(int followerId, int followeeId) {
        if (following.count(followerId)) {
            following[followerId].erase(followeeId);
        }
    }
};