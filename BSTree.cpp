#include "BSTree.hpp"
#include <fstream>

namespace bst {
    // add num in Tree
    BSTree::Node *BSTree::add_uzel(Node *node, int num) {
        if (node == nullptr) return new Node{num, nullptr, nullptr};
        if (num < node->data) node->left = add_uzel(node->left, num);
        else if (num > node->data) node->right = add_uzel(node->right, num);
        return node;
    }

    // search min num in Tree
    BSTree::Node *BSTree::find_min(Node *node) {
        while (node->left != nullptr) node = node->left;
        return node;
    }

    // del num from Tree
    BSTree::Node *BSTree::remove_uzel(Node *node, int num) {
        if (node == nullptr) return nullptr;
        if (num < node->data) node->left = remove_uzel(node->left, num);
        else if (num > node->data) node->right = remove_uzel(node->right, num);
        else {
            // first situation when none left baby
            if (node->left == nullptr) {
                Node *temp = node->right;
                delete node;
                return temp;
            }
            // second situation when none right baby
            if (node->right == nullptr) {
                Node *temp = node->left;
                delete node;
                return temp;
            }
            // third situation when have bose baby
            Node *min = find_min(node->right);
            node->data = min->data;
            node->right = remove_uzel(node->right, min->data);
        }
        return node;
    }

    // check num in tree T/F
    bool BSTree::find_uzel(Node *node, int num) {
        if (node == nullptr) return false;
        if (num == node->data) return true;
        if (num < node->data) return find_uzel(node->left, num);
        else return find_uzel(node->right, num);
    }

    // remove all nums in tree
    void BSTree::clear_Tree(Node *node) {
        if (node == nullptr) return;
        clear_Tree(node->left);
        clear_Tree(node->right);
        delete node;
    }

    // copy Tree / copypast PREorder
    BSTree::Node *BSTree::clone_tree(Node *node) {
        if (node == nullptr) return nullptr;
        Node *copy = new Node{node->data, nullptr, nullptr};
        copy->left = clone_tree(node->left);
        copy->right = clone_tree(node->right);
        return copy;
    }

    // slianie Trees
    BSTree::Node *BSTree::input_Tree(Node *target, Node *other) {
        if (other == nullptr) return target;
        target = add_uzel(target, other->data);
        target = input_Tree(target, other->left);
        target = input_Tree(target, other->right);
        return target;
    }

    // left root right
    void BSTree::print_INorder(Node *node, std::ostream &out) {
        if (node == nullptr) return;
        print_INorder(node->left, out);
        out << node->data << ' ';
        print_INorder(node->right, out);
    }

    // root left right
    void BSTree::print_PREorder(Node *node, std::ostream &out) {
        if (node == nullptr) return;
        out << node->data << ' ';
        print_PREorder(node->left, out);
        print_PREorder(node->right, out);
    }

    // left right root
    void BSTree::print_POSTorder(Node *node, std::ostream &out) {
        if (node == nullptr) return;
        print_POSTorder(node->left, out);
        print_POSTorder(node->right, out);
        out << node->data << ' ';
    }

    // save Tree in file (copypast PREorder)
    void BSTree::save_to_file(Node *node, std::ostream &out) {
        if (node == nullptr) return;
        out << node->data << ' ';
        save_to_file(node->left, out);
        save_to_file(node->right, out);
    }

    // public

    // default empty tree
    BSTree::BSTree() : root(nullptr) {}

    // copy tree constructor
    BSTree::BSTree(const BSTree &other) : root(clone_tree(other.root)) {}

    // move tree constructor
    BSTree::BSTree(BSTree &&other) noexcept : root(other.root) {
        other.root = nullptr;
    }

    // delete tree automatic
    BSTree::~BSTree() {
        clear_Tree(root);
        root = nullptr;
    }

    // copy operator =
    BSTree &BSTree::operator=(const BSTree &other) {
        if (this == &other) return *this;
        Node *new_root = clone_tree(other.root);
        clear_Tree(root);
        root = new_root;
        return *this;
    }

    // move operator =
    BSTree &BSTree::operator=(BSTree &&other) noexcept {
        if (this == &other) return *this;
        clear_Tree(root);
        root = other.root;
        other.root = nullptr;
        return *this;
    }

    // check tree is empty T/F
    bool BSTree::empty() const {
        return root == nullptr;
    }

    // add num in Tree
    void BSTree::add_uzel(int num) {
        root = add_uzel(root, num);
    }

    // del num from Tree
    void BSTree::remove_uzel(int num) {
        root = remove_uzel(root, num);
    }

    // check num in tree T/F
    bool BSTree::find_uzel(int num) const {
        return find_uzel(root, num);
    }

    // remove all nums in tree
    void BSTree::clear_Tree() {
        clear_Tree(root);
        root = nullptr;
    }

    // root left right
    void BSTree::print_PREorder(std::ostream &out) const {
        print_PREorder(root, out);
    }

    // left root right
    void BSTree::print_INorder(std::ostream &out) const {
        print_INorder(root, out);
    }

    // left right root
    void BSTree::print_POSTorder(std::ostream &out) const {
        print_POSTorder(root, out);
    }

    // slianie 2 Trees
    void BSTree::input_Tree(const BSTree &other) {
        if (this == &other) return;
        root = input_Tree(root, other.root);
    }

    // slianie many Trees
    void BSTree::input_Many_Tree(const std::vector<BSTree> &others) {
        for (std::size_t i = 0; i < others.size(); ++i) {
            input_Tree(others[i]);
        }
    }

    // save Tree in file
    bool BSTree::save_to_file(const std::string &filename) const {
        std::ofstream out(filename);
        if (!out.is_open()) return false;
        save_to_file(root, out);
        return true;
    }

    // load Tree from file
    bool BSTree::load_from_file(const std::string &filename) {
        std::ifstream in(filename);
        if (!in.is_open()) return false;
        Node *new_root = nullptr;
        int num;
        while (in >> num) {
            new_root = add_uzel(new_root, num);
        }
        clear_Tree(root);
        root = new_root;
        return true;
    }

    // print tree with cout <<
    std::ostream &operator<<(std::ostream &out, const BSTree &tree) {
        BSTree::print_INorder(tree.root, out);
        return out;
    }
}
