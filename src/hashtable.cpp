#include "hashtable.h"

HashTable::HashTable(size_t bucketCount) : buckets_(bucketCount ? bucketCount : 1) {}

// TODO: Implement separate chaining insert/update
bool HashTable::insert(const std::string& key, const ItemHandle& value) {
    if (buckets_.empty()) {
        return false;
    }

    // Get bucket index
	size_t bucketIndex = indexFor(key);

    // Check if key already exists
    for (auto& n : buckets_[bucketIndex]) {
        if (n.first == key) {
            n.second = value;
            return false;
        }
    }

    // Insert new node 
	buckets_[bucketIndex].emplace_back(key, value);
	size_++;
    return true;
}

// TODO: Implement find (non-const)
ItemHandle* HashTable::find(const std::string& key) {
    if (buckets_.empty()) {
        return nullptr;
    }

	size_t bucketIndex = indexFor(key);

    for (auto& n : buckets_[bucketIndex]) {
        if (n.first == key) {
			return &n.second;
        }
    }

    return nullptr; // not found
}

// TODO: Implement find (const)
const ItemHandle* HashTable::find(const std::string& key) const {
	if (buckets_.empty()) {
		return nullptr;
	}

    size_t bucketIndex = indexFor(key);

    for (const auto& n : buckets_[bucketIndex]) {
        if (n.first == key) {
            return &n.second;
        }
    }

    return nullptr; // not found
}

// TODO: Implement erase
bool HashTable::erase(const std::string& key) {
	if (buckets_.empty()) {
		return false;
	}

    size_t bucketIndex = indexFor(key);

    for (auto it = buckets_[bucketIndex].begin(); it != buckets_[bucketIndex].end(); ++it) {
        if (it->first == key) {
			buckets_[bucketIndex].erase(it);
			--size_;
			return true;
        }
    }

	return false; // not found
}
