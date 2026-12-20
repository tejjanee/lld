
#include <iostream>
#include <unordered_map>
#include <string>
#include <mutex>
#include <chrono>

using namespace std;

class CacheManager {

private:

    // Store key-value pairs
    unordered_map<string, string> cache;

    // Store expiry time of each key
    unordered_map<string, long long> expiry;

    mutex mtx;

    // Private constructor
    CacheManager() {}

public:

    // Prevent copying
    CacheManager(const CacheManager&) = delete;
    CacheManager& operator=(const CacheManager&) = delete;

    // Thread-safe Singleton
    static CacheManager& getInstance() {

        static CacheManager instance;

        return instance;
    }

    // Insert data
    void put(string key, string value, int ttl = 0) {

        lock_guard<mutex> lock(mtx);

        cache[key] = value;

        if (ttl > 0) {
            long long currentTime =
                chrono::duration_cast<chrono::seconds>(
                    chrono::steady_clock::now().time_since_epoch()
                ).count();

            expiry[key] = currentTime + ttl;
        }
        else {
            expiry.erase(key);
        }
    }

    // Get data
    string get(string key) {

        lock_guard<mutex> lock(mtx);

        if (cache.find(key) == cache.end()) {
            return "null";
        }

        long long currentTime =
            chrono::duration_cast<chrono::seconds>(
                chrono::steady_clock::now().time_since_epoch()
            ).count();

        // Check whether key has expired
        if (expiry.find(key) != expiry.end()) {

            if (currentTime >= expiry[key]) {
                cache.erase(key);
                expiry.erase(key);

                return "null";
            }
        }

        return cache[key];
    }

    // Remove data
    void remove(string key) {

        lock_guard<mutex> lock(mtx);

        cache.erase(key);
        expiry.erase(key);
    }

    // Get cache size
    int size() {

        lock_guard<mutex> lock(mtx);

        return cache.size();
    }
};

int main() {

    CacheManager& cache1 = CacheManager::getInstance();
    CacheManager& cache2 = CacheManager::getInstance();

    cout << boolalpha;
    cout << "Same instance? " << (&cache1 == &cache2) << endl;

    // Component A inserts data
    cache1.put("user:42", "Alice", 5);
    cache1.put("config:theme", "dark");

    // Component B retrieves data
    cout << "User: " << cache2.get("user:42") << endl;
    cout << "Theme: " << cache2.get("config:theme") << endl;

    cout << "Cache size: " << cache2.size() << endl;

    return 0;
}
