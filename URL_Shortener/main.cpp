#include <bits/stdc++.h>
#include "strategy/IKeyGenerationStrategy.cpp"
#include "service/URLSERVICE.cpp"

using namespace std;

int main() {
    auto strategy = make_shared<Base62KeyGenerationStrategy>();
    URLService shortener(strategy);

    string short1 = shortener.shortenURL("https://www.nitm.ac.in/departments/cse", "", 3600);
    string short2 = shortener.shortenURL("https://codeforces.com/contest/1900", "", 3600);
    string customShort = shortener.shortenURL("https://github.com", "my-git", 0);

    cout << "Generated Short Key 1: " << short1 << "\n";
    cout << "Generated Short Key 2: " << short2 << "\n";
    cout << "Custom Short Key:      " << customShort << "\n\n";

    cout << "Resolved Key 1: " << shortener.resolveURL(short1) << "\n";
    cout << "Clicks for Key 1: " << shortener.getClicks(short1) << "\n";

    return 0;
}