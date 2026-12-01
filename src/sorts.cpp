#include "sorts.h"
#include <algorithm>

namespace {

	// Helper comparator using operator< to determine order based on ascending/descending flag
    inline bool comesBefore(const ItemHandle& a, const ItemHandle& b, bool ascending) {
        if (ascending) {
            return a < b;
        }
        else {
            return b < a;
        }
    }

	// Recursive helper function for merge sort
    void mergeSortHelper(std::vector<ItemHandle>& a, std::size_t left, std::size_t right, bool ascending) {
		// Base Case: slice has 0 or 1 elements, already sorted
        if (right - left <= 1) {
            return;
        }

        // Recursive Call
		// split slice into two halves, sort each half
        std::size_t mid = left + (right - left) / 2;
        mergeSortHelper(a, left, mid, ascending);
        mergeSortHelper(a, mid, right, ascending);

		// merge the two sorted halves back together
        std::vector<ItemHandle> temp;
        temp.reserve(right - left);

        std::size_t i = left;
        std::size_t j = mid;

        while (i < mid && j < right) {
            // right element comes before left element -> take from the right half
            if (comesBefore(a[j], a[i], ascending)) {
                temp.push_back(std::move(a[j]));
                ++j;
            }
			// left element comes before right element OR equivalent -> take from the left half
            else {
                temp.push_back(std::move(a[i]));
                ++i;
            }
        }

		// sort remaining elements from either half (only one of these loops will run)
        while (i < mid) {
            temp.push_back(std::move(a[i]));
            ++i;
        }

        while (j < right) {
            temp.push_back(std::move(a[j]));
            ++j;
        }

        // copy merged elements back into original vector
        for (std::size_t k = 0; k < temp.size(); ++k) {
            a[left + k] = std::move(temp[k]);
        }
    }

}

// TODO: Implement stable insertion sort on vector<ItemHandle>
void insertionSortItems(std::vector<ItemHandle>& a, bool ascending) {
	for (std::size_t i = 1; i < a.size(); ++i) {
		ItemHandle key = std::move(a[i]);
		std::size_t j = i;

        while ((j > 0) && comesBefore(key, a[j - 1], ascending)) {
			a[j] = std::move(a[j - 1]);
			--j;
		}
		a[j] = std::move(key);
	}
}

// TODO: Implement stable merge sort on vector<ItemHandle>
void mergeSortItems(std::vector<ItemHandle>& a, bool ascending) {
    if (a.size() <= 1) {
        return;
    }
    mergeSortHelper(a, 0, a.size(), ascending);
}

void sortItems(std::vector<ItemHandle>& a, SortAlgo algo, bool ascending) {
    switch (algo) {
        case SortAlgo::Insertion: insertionSortItems(a, ascending); break;
        case SortAlgo::Merge:     mergeSortItems(a,     ascending); break;
    }
}
