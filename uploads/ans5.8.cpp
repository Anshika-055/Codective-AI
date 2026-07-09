#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>

using namespace std;

struct Tweet {
    int time;
    int id;
    int userId;
    int index; // Position in the user's tweet vector
};

// Comparator for Max-Heap (most recent time at the top)
struct TweetComparator {
    bool operator()(const Tweet& a, const Tweet& b) {
        return a.time < b.time;
    }
};

class Twitter {
private:
    int timer;
    unordered_map<int, unordered_set<int>> following;
    unordered_map<int, vector<pair<int, int>>> userTweets;

public:
    Twitter() : timer(0) {}

    void postTweet(int userId, int tweetId) {
        userTweets[userId].push_back({timer++, tweetId});
    }

    vector<int> getNewsFeed(int userId) {
        priority_queue<Tweet, vector<Tweet>, TweetComparator> pq;

        // 1. Add the user's latest tweet to the heap
        if (userTweets.count(userId) && !userTweets[userId].empty()) {
            int lastIdx = userTweets[userId].size() - 1;
            pq.push({userTweets[userId][lastIdx].first, userTweets[userId][lastIdx].second, userId, lastIdx});
        }

        // 2. Add the latest tweet of every followee to the heap
        for (int followeeId : following[userId]) {
            if (userTweets.count(followeeId) && !userTweets[followeeId].empty()) {
                int lastIdx = userTweets[followeeId].size() - 1;
                pq.push({userTweets[followeeId][lastIdx].first, userTweets[followeeId][lastIdx].second, followeeId, lastIdx});
            }
        }

        vector<int> res;
        // 3. Pull the top 10 tweets
        while (!pq.empty() && res.size() < 10) {
            Tweet top = pq.top();
            pq.pop();
            res.push_back(top.id);

            // If this user has more (older) tweets, push the next one into the heap
            if (top.index > 0) {
                int nextIdx = top.index - 1;
                pq.push({userTweets[top.userId][nextIdx].first, userTweets[top.userId][nextIdx].second, top.userId, nextIdx});
            }
        }
        return res;
    }

    void follow(int followerId, int followeeId) {
        if (followerId != followeeId) following[followerId].insert(followeeId);
    }

    void unfollow(int followerId, int followeeId) {
        following[followerId].erase(followeeId);
    }
};