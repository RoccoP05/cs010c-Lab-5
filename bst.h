
#include <memory>
#include <utility>
#include <iostream>
#include <stdexcept>
template <typename K>
class BST {
    public:
        // Return whether @key is found in tree
        bool Contains(const K& key);
        // Return max key in tree
        const K& Max();
        // Return min key in tree
        const K& Min();
        // Insert @key in tree
        void Insert(const K &key);
        // Remove @key from tree
        void Remove(const K &key);
        // Print tree in-order
        void Print();
        // Lowest common ancestor
        const K& LCA(const K& key1, const K& key2);
        // Check if tree is BST
        bool CheckBST();
    private:
        struct Node{
            K key;
            std::unique_ptr<Node> left;
            std::unique_ptr<Node> right;
        };

        std::unique_ptr<Node> root;
        // Useful recursive helper methods
        Node* Min(Node *n);
        void Insert(std::unique_ptr<Node> &n, const K &key);
        void Remove(std::unique_ptr<Node> &n, const K &key);
        void Print(Node *n, int level);
        bool InorderCheck(Node* n, const K*& prev);
        bool Contains(Node* n, const K& key);
};

// TODO: Q2.1
template <typename K>
bool BST<K>::Contains(const K &key) {
    return Contains(root.get(), key);
}

template <typename K>
bool BST<K>::Contains(Node* n, const K &key) {
    if (!n) return false;
    if (key == n->key) return true;
    if (key < n->key) return Contains(n->left.get(), key);
    return Contains(n->right.get(), key);
}

// TODO: Q2.2
template <typename K>
const K& BST<K>::LCA(const K& key1, const K& key2) {
    Node* n = root.get();
    while(n){
        //Both keys are less go left
        if(key1 < n->key && key2 < n->key){
            n = n->left.get();
        }
        //Both keys are greater go right
        else if (key1 > n->key && key2 > n->key)
        {
            n = n->right.get();
        }
        else{
            //Keys diverge so LCA is found
            return n->key;
        }
    }
    throw std::runtime_error("No LCA found: key not in tree");
}

// TODO: Q2.3
template <typename K>
bool BST<K>::CheckBST() {
    //Check with in order traversal
    const K* prev = nullptr;
    return InorderCheck(root.get(), prev);
}

//In order traversal helper function
template <typename K>
bool BST<K>::InorderCheck(Node* n, const K*& prev) {
    if (!n) return true;

    if (!InorderCheck(n->left.get(), prev))
        return false;

    // Current node must be greater than previous
    if (prev && n->key <= *prev)
        return false;
    prev = &n->key;

    return InorderCheck(n->right.get(), prev);
}


template <typename K>
const K& BST<K>::Max(void) {
    Node *n = root.get();
    while (n->right)
    n = n->right.get();
    return n->key;
}

template <typename K>
const K& BST<K>::Min(void) {
    return Min(root.get())->key;
}

template <typename K>
typename BST<K>::Node* BST<K>::Min(Node *n) {
    if (n->left)
    return Min(n->left.get());
    else
    return n;
}

template <typename K>
void BST<K>::Insert(const K &key) {
    Insert(root, key);
}

template <typename K>
void BST<K>::Insert(std::unique_ptr<Node> &n, const K &key) {
    if (!n)
        n = std::unique_ptr<Node>(new Node{key});
    else if (key < n->key)
        Insert(n->left, key);
    else if (key > n->key)
        Insert(n->right, key);
    else
        std::cerr << "Key " << key << " already inserted!\n";
}

template <typename K>
void BST<K>::Remove(const K &key) {
    Remove(root, key);
}

template <typename K>
void BST<K>::Remove(std::unique_ptr<Node> &n, const K &key) {
    // Key not found
    if (!n) return;

    if (key < n->key) {
        Remove(n->left, key);
    } else if (key > n->key) {
        Remove(n->right, key);
    } else {
            // Found node
        if (n->left && n->right) {
            // Two children: replace with min node in right subtree
            n->key = Min(n->right.get())->key;
            Remove(n->right, n->key);
        } else {
            // Replace with only child or with nullptr
            n = std::move((n->left) ? n->left : n->right);
        }
    }
}

template <typename K>
void BST<K>::Print() {
    Print(root.get(), 1);
    std::cout << std::endl;
}

template <typename K>
void BST<K>::Print(Node *n, int level) {
    if (!n) return;

    Print(n->left.get(), level + 1);
    std::cout << n->key
    << " [" << level << "] ";
    Print(n->right.get(), level + 1);
}