#pragma once

#include <bits/stdc++.h>
#include "../models/URL_Mapper.cpp"
#include "../strategy/IKeyGenerationStrategy.cpp"

using namespace std;

class URLService {
private:
    unordered_map<string, shared_ptr<URLMapper>> urlMappings;
    unordered_map<string, string> reverseMappings;
    shared_ptr<IKeyGenerationStrategy> keyGenStrategy;

public:
    explicit URLService(shared_ptr<IKeyGenerationStrategy> strategy)
        : keyGenStrategy(move(strategy)) {}

    string shortenURL(string longUrl, const string& customAlias = "", long long ttlSeconds = 0) {
        if (!keyGenStrategy) {
            throw runtime_error("Key generation strategy is not configured.");
        }

        if (!customAlias.empty()) {
            if (urlMappings.find(customAlias) != urlMappings.end()) {
                throw runtime_error("Custom alias already exists.");
            }

            auto urlMapping = make_shared<URLMapper>(customAlias, longUrl, ttlSeconds);
            urlMappings[customAlias] = urlMapping;
            reverseMappings[longUrl] = customAlias;
            return customAlias;
        }

        auto reverseIt = reverseMappings.find(longUrl);
        if (reverseIt != reverseMappings.end()) {
            auto mappingIt = urlMappings.find(reverseIt->second);
            if (mappingIt != urlMappings.end()) {
                if (!mappingIt->second->isExpired()) {
                    return reverseIt->second;
                }

                urlMappings.erase(mappingIt);
                reverseMappings.erase(reverseIt);
            }
        }

        string shortKey;
        do {
            shortKey = keyGenStrategy->generateKey();
        } while (urlMappings.find(shortKey) != urlMappings.end());

        auto urlMapping = make_shared<URLMapper>(shortKey, longUrl, ttlSeconds);
        urlMappings[shortKey] = urlMapping;
        reverseMappings[longUrl] = shortKey;
        return shortKey;
    }

    string resolveURL(const string& shortKey) {
        auto it = urlMappings.find(shortKey);
        if (it == urlMappings.end()) {
            throw runtime_error("Short URL does not exist.");
        }
        if (it->second->isExpired()) {
            reverseMappings.erase(it->second->getLongUrl());
            urlMappings.erase(it);
            throw runtime_error("Short URL has expired.");
        }

        it->second->incrementClickCount();
        return it->second->getLongUrl();
    }

    int getClicks(const string& shortKey) {
        auto it = urlMappings.find(shortKey);
        if (it != urlMappings.end()) {
            return static_cast<int>(it->second->getClickCount());
        }
        return 0;
    }
};