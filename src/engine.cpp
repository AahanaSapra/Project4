#include "engine.h"
#include "provided.h"
#include <iostream>

Engine::Engine(size_t hashBuckets) : byName_(hashBuckets) {}

void Engine::loadCSV(const std::string& path) {
    using provided::now; using provided::ms_between;
    auto t0 = now();
    std::vector<ItemHandle> items;
    size_t skipped = 0;
    if (!provided::readCSV(path, items, skipped)) {
        std::cout << "ERROR: cannot open " << path << "\n";
        return;
    }
    size_t loaded = 0;
    for (const auto& h : items) {
        if (add(h)) ++loaded;
    }
    auto t1 = now();
    std::cout << "LOADED " << loaded << " (skipped " << skipped << ") in "
              << ms_between(t0, t1) << " ms\n";
}

bool Engine::add(const ItemHandle& item) {
	// Check if item name already exists in hash table
    if (findByName(item.name()) != nullptr) {
        return false;
    }

    // Insert into both structures
    byName_.insert(item.name(), item);
    ordered_.insert(item);
    return true;
}

bool Engine::eraseByName(const std::string& name) {
	// Check if item name exists in hash table
	const ItemHandle* item = findByName(name);
	if (item == nullptr) {
		return false;
	}

	// Copy handle before erasing from hash table
	ItemHandle item_copy = *item;

	// Erase from both structures
	byName_.erase(name);
	return ordered_.erase(item_copy);
}

const ItemHandle* Engine::findByName(const std::string& name) const {
    return byName_.find(name);
}

void Engine::listInOrder(std::vector<ItemHandle>& out) const {
    ordered_.inorder(out);
}

void Engine::sortSnapshot(std::vector<ItemHandle>& out, SortAlgo algo, bool ascending) const {
    ordered_.inorder(out);
    sortItems(out, algo, ascending);
}
