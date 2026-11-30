#include "bst.h"

BST::BST() = default;
BST::~BST() { clear(root_); }

void BST::clear(Node* n) {
    if (!n) return;
    clear(n->left);
    clear(n->right);
    delete n;
}

// TODO: Implement insert (ignore duplicate)
BST::Node* BST::insertNode(Node* n, const ItemHandle& v, bool& added) {
    (void)n; (void)v; added = false;
    return n; // STUB
}

void BST::insert(const ItemHandle& v) {
    bool added = false;
    root_ = insertNode(root_, v, added);
    if (added) ++size_;
}

// TODO: Implement contains
bool BST::containsNode(Node* n, const ItemHandle& v) {
	// Base Case 1: empty tree or reach end without finding target value
    if (n == nullptr) {
        return false;
    }
    // Base Case 2: current value matches target value
	else if (n->val == v) {
		return true;
	}
    // Recursive Call
	// traverse left subtree if target value is less than current value
    else if (v < n->val) {
        return containsNode(n->left, v);
    }
	// traverse right subtree if target value is greater than current value
    else {
        return containsNode(n->right, v);
    }

}
bool BST::contains(const ItemHandle& v) const { return containsNode(root_, v); }

// TODO: Implement inorder traversal
void BST::inorderWalk(Node* n, std::vector<ItemHandle>& out) {
    // Base Case
    if (n == nullptr) {
		return;
    }

    // Recursive Call
	// traverse left subtree
	inorderWalk(n->left, out);

    // visit current node
	out.push_back(n->val);

	// traverse right subtree
	inorderWalk(n->right, out);
}
void BST::inorder(std::vector<ItemHandle>& out) const { out.clear(); inorderWalk(root_, out); }

// TODO: Implement validity check (strict BST)
bool BST::isValid(Node* n, const ItemHandle* lo, const ItemHandle* hi) {
	// Base Case 1: empty tree is valid
	if (n == nullptr) {
		return true;
	}

	// Base Case 2: current node value within bounds (lo, hi)
	if (((lo != nullptr) && ((n->val < *lo) || (n->val == *lo))) ||
        ((hi != nullptr) && ((*hi < n->val) || (n->val == *hi)))) {
		return false;
	}

	// Recursive Call
	// left subtree values less that current node value
    // right subtree values greater than current node value
    return isValid(n->left, lo, &n->val) && isValid(n->right, &n->val, hi); // pass n->val as ptr
    
}
bool BST::isValidBST() const { return isValid(root_, nullptr, nullptr); }

// Helper for two-child delete (successor)
BST::Node* BST::detachMin(Node* n, Node*& minNode) {
    // STUB for now
    minNode = nullptr;
    return n;
}

// TODO: Implement erase (leaf / one child / two children via successor)
BST::Node* BST::eraseNode(Node* n, const ItemHandle& v, bool& erased) {
    (void)n; (void)v; erased = false;
    return n; // STUB
}

bool BST::erase(const ItemHandle& v) {
    bool erased = false;
    root_ = eraseNode(root_, v, erased);
    if (erased) --size_;
    return erased;
}
