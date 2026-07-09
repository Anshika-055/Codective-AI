class Twitter {
public:
    int time;
    
    unordered_map<int, unordered_set<int>> following;
    unordered_map<int, vector<pair<int,int>>> tweets;

    Twitter() {
        time = 0;
    }
    
    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({time++, tweetId});
    }
    
    vector<int> getNewsFeed(int userId) {
        vector<int> result;
        
        // max heap: {time, tweetId, userId, index}
        priority_queue<vector<int>> pq;
        
        // include self
        if (!tweets[userId].empty()) {
            int i = tweets[userId].size() - 1;
            pq.push({tweets[userId][i].first, tweets[userId][i].second, userId, i});
        }
        
        // include followees
        for (auto followee : following[userId]) {
            if (!tweets[followee].empty()) {
                int i = tweets[followee].size() - 1;
                pq.push({tweets[followee][i].first, tweets[followee][i].second, followee, i});
            }
        }
        
        // get top 10
        while (!pq.empty() && result.size() < 10) {
            auto curr = pq.top(); pq.pop();
            
            int time = curr[0];
            int tweetId = curr[1];
            int user = curr[2];
            int idx = curr[3];
            
            result.push_back(tweetId);
            
            // move to previous tweet of same user
            if (idx > 0) {
                pq.push({tweets[user][idx-1].first, tweets[user][idx-1].second, user, idx-1});
            }
        }
        
        return result;
    }
    
    void follow(int followerId, int followeeId) {
        if (followerId != followeeId)
            following[followerId].insert(followeeId);
    }
    
    void unfollow(int followerId, int followeeId) {
        following[followerId].erase(followeeId);
    }
};