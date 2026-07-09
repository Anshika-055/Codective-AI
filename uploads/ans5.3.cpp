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
        priority_queue<pair<int,int>> pq; // {time, tweetId}
        
        // include user's own tweets
        for (auto &t : tweets[userId]) {
            pq.push(t);
        }
        
        // include followees' tweets
        for (auto &followee : following[userId]) {
            for (auto &t : tweets[followee]) {
                pq.push(t);
            }
        }
        
        vector<int> result;
        
        int count = 10;
        while (!pq.empty() && count--) {
            result.push_back(pq.top().second);
            pq.pop();
        }
        
        return result;
    }
    
    void follow(int followerId, int followeeId) {
        if (followerId == followeeId) return;
        following[followerId].insert(followeeId);
    }
    
    void unfollow(int followerId, int followeeId) {
        following[followerId].erase(followeeId);
    }
};