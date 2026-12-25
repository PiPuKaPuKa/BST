#pragma once
#include <iostream>
#include <string>
#include <vector>

namespace bst {
    class BSTree {
    private:
        struct Node {
            int data;
            Node *left;
            Node *right;
        };

        Node *root;

        // add num in Tree
        static Node *add_uzel(Node *node, int num);

        // del num from Tree
        static Node *remove_uzel(Node *node, int num);

        // check num in tree T/F
        static bool find_uzel(Node *node, int num);

        // search min num in Tree
        static Node *find_min(Node *node);

        // remove all nums in tree
        static void clear_Tree(Node *node);

        // copy Tree
        static Node *clone_tree(Node *node);

        // slianie Trees
        static Node *input_Tree(Node *target, Node *other);

        // left root right
        static void print_INorder(Node *node, std::ostream &out);

        // root left right
        static void print_PREorder(Node *node, std::ostream &out);

        // left right root
        static void print_POSTorder(Node *node, std::ostream &out);

        // save Tree in file
        static void save_to_file(Node *node, std::ostream &out);

    public:
        // default empty tree
        BSTree();

        // copy tree constructor
        BSTree(const BSTree &other);

        // move tree constructor
        BSTree(BSTree &&other) noexcept;

        // delete tree automatic
        ~BSTree();

        // copy operator =
        BSTree &operator=(const BSTree &other);

        // move operator =
        BSTree &operator=(BSTree &&other) noexcept;

        // check tree is empty T/F
        bool empty() const;

        // add num in Tree
        void add_uzel(int num);

        // del num from Tree
        void remove_uzel(int num);

        // check num in tree T/F
        bool find_uzel(int num) const;

        // remove all nums in tree
        void clear_Tree();

        // root left right
        void print_PREorder(std::ostream &out = std::cout) const;

        // left root right
        void print_INorder(std::ostream &out = std::cout) const;

        // left right root
        void print_POSTorder(std::ostream &out = std::cout) const;

        // slianie 2 Trees
        void input_Tree(const BSTree &other);

        // slianie many Trees
        void input_Many_Tree(const std::vector<BSTree> &others);

        // save Tree in file
        bool save_to_file(const std::string &filename) const;

        // load Tree from file
        bool load_from_file(const std::string &filename);

        // print tree with cout <<
        friend std::ostream &operator<<(std::ostream &out, const BSTree &tree);
    };
}
