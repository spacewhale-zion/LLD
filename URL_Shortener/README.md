# URL Shortener Low-Level Design

This project is a C++ URL shortener that creates short keys, resolves them to long URLs, and tracks basic link metadata.

## Features

- Generates keys with a Base62 key-generation strategy.
- Supports caller-provided custom aliases.
- Reuses an existing unexpired key when shortening the same URL again.
- Supports optional expiration with a time-to-live (TTL) in seconds.
- Resolves keys to long URLs and tracks click counts.

## Main Components

- `URLService` creates and resolves short URLs, checks aliases and expiration, and maintains URL mappings.
- `URLMapper` stores the long URL, short key, creation and expiration times, and click count.
- `IKeyGenerationStrategy` allows key generation to be replaced; `Base62KeyGenerationStrategy` provides the current implementation.
- `main.cpp` demonstrates generated keys, a custom alias, resolution, and click-count lookup.

## Class Diagram

See [URLSHORTENER.png](URLSHORTENER.png).

## Build and Run

From this directory, compile `main.cpp` (it includes the implementation files):

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp -o url_shortener.exe
.\url_shortener.exe
```

## Source Files

- [Entry point](main.cpp)
- [URL service](service/URLSERVICE.cpp)
- [URL mapping model](models/URL_Mapper.cpp)
- [Key-generation strategy](strategy/IKeyGenerationStrategy.cpp)
