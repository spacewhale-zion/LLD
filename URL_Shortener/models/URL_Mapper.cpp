#pragma once

#include <bits/stdc++.h>

using namespace std;

class URLMapper {
private:
    string longUrl;
    string shortKey;
    long long createdAt;
    long long expiresAt;
    atomic<long long> clickCount;

public:
    URLMapper(string key, string url, long long ttlSeconds = 0)
        : longUrl(move(url)),
          shortKey(move(key)),
          createdAt(std::chrono::duration_cast<std::chrono::seconds>(
                        std::chrono::system_clock::now().time_since_epoch())
                        .count()),
          expiresAt(ttlSeconds > 0 ? createdAt + ttlSeconds : 0),
          clickCount(0) {}

    string getLongUrl() const {
        return longUrl;
    }

    string getShortKey() const {
        return shortKey;
    }

    long long getCreatedAt() const {
        return createdAt;
    }

    long long getExpiresAt() const {
        return expiresAt;
    }

    long long getClickCount() const {
        return clickCount.load();
    }

    bool isExpired() const {
        if (expiresAt == 0) return false;

        long long currentEpoch = std::chrono::duration_cast<std::chrono::seconds>(
                                     std::chrono::system_clock::now().time_since_epoch())
                                     .count();
        return currentEpoch >= expiresAt;
    }

    void incrementClickCount() {
        ++clickCount;
    }
};


