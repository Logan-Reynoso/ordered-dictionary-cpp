#pragma once
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Dictionary {
    struct Node;
    using Link = std::unique_ptr<Node>;
    struct Node {
        std::string key;
        int value;
        bool red = true;
        Link left, right;
        Node(std::string k, int v): key(std::move(k)), value(v) {}
    };
    Link root_;
    std::size_t size_ = 0;
    static bool red(const Link& n) { return n && n->red; }
    static void left(Link& h) {
        Link n = std::move(h->right);
        h->right = std::move(n->left);
        n->red = h->red; h->red = true;
        n->left = std::move(h); h = std::move(n);
    }
    static void right(Link& h) {
        Link n = std::move(h->left);
        h->left = std::move(n->right);
        n->red = h->red; h->red = true;
        n->right = std::move(h); h = std::move(n);
    }
    static void flip(Link& h) {
        h->red = !h->red; h->left->red = !h->left->red; h->right->red = !h->right->red;
    }
    static void balance(Link& h) {
        if (red(h->right) && !red(h->left)) left(h);
        if (red(h->left) && red(h->left->left)) right(h);
        if (red(h->left) && red(h->right)) flip(h);
    }
    static void borrow_left(Link& h) {
        flip(h);
        if (red(h->right->left)) { right(h->right); left(h); flip(h); }
    }
    static void borrow_right(Link& h) {
        flip(h);
        if (red(h->left->left)) { right(h); flip(h); }
    }
    static bool insert(Link& h, const std::string& key, int value) {
        if (!h) { h = std::make_unique<Node>(key,value); return true; }
        bool created;
        if (key < h->key) created = insert(h->left,key,value);
        else if (h->key < key) created = insert(h->right,key,value);
        else { h->value = value; created = false; }
        balance(h);
        return created;
    }
    static Link extract_min(Link& h) {
        if (!h->left) return std::move(h);
        if (!red(h->left) && !red(h->left->left)) borrow_left(h);
        Link out = extract_min(h->left);
        balance(h);
        return out;
    }
    static void erase(Link& h, const std::string& key) {
        if (key < h->key) {
            if (!red(h->left) && !red(h->left->left)) borrow_left(h);
            erase(h->left,key);
        } else {
            if (red(h->left)) right(h);
            if (key == h->key && !h->right) { h.reset(); return; }
            if (!red(h->right) && !red(h->right->left)) borrow_right(h);
            if (key == h->key) {
                Link next = extract_min(h->right);
                next->red = h->red;
                next->left = std::move(h->left);
                next->right = std::move(h->right);
                h = std::move(next);
            } else erase(h->right,key);
        }
        balance(h);
    }
    const Node* find(const std::string& key) const {
        const Node* p = root_.get();
        while (p && key != p->key)
            p = (key < p->key ? p->left : p->right).get();
        return p;
    }
    static Link clone(const Link& h) {
        if (!h) return {};
        auto n = std::make_unique<Node>(h->key,h->value);
        n->red = h->red;
        n->left = clone(h->left); n->right = clone(h->right);
        return n;
    }
    static void collect(const Link& h, std::vector<std::pair<std::string,int>>& out, bool reverse) {
        if (!h) return;
        collect(reverse ? h->right : h->left,out,reverse);
        out.emplace_back(h->key,h->value);
        collect(reverse ? h->left : h->right,out,reverse);
    }
    static int verify(const Link& h,const std::string* lo,const std::string* hi,std::size_t& count) {
        if (!h) return 1;
        if ((lo && h->key <= *lo) || (hi && h->key >= *hi) || red(h->right) || (h->red && red(h->left)))
            throw std::logic_error("bad key order or red link");
        ++count;
        const int a = verify(h->left,lo,&h->key,count), b = verify(h->right,&h->key,hi,count);
        if (a != b) throw std::logic_error("unequal black heights");
        return a + !h->red;
    }
public:
    Dictionary() = default;
    Dictionary(const Dictionary& other): root_(clone(other.root_)), size_(other.size_) {}
    Dictionary& operator=(const Dictionary& other) {
        if (this != &other) { auto next = clone(other.root_); root_ = std::move(next); size_ = other.size_; }
        return *this;
    }
    std::size_t size() const { return size_; }
    bool contains(const std::string& key) const { return find(key) != nullptr; }
    int get(const std::string& key) const {
        const Node* p = find(key);
        if (!p) throw std::out_of_range("missing key");
        return p->value;
    }
    void set(const std::string& key, int value) { size_ += insert(root_,key,value); root_->red = false; }
    bool remove(const std::string& key) {
        if (!contains(key)) return false;
        if (!red(root_->left) && !red(root_->right)) root_->red = true;
        erase(root_,key);
        if (root_) root_->red = false;
        --size_;
        return true;
    }
    void clear() { root_.reset(); size_ = 0; }
    auto entries(bool reverse = false) const {
        std::vector<std::pair<std::string,int>> out;
        out.reserve(size_);
        collect(root_,out,reverse);
        return out;
    }
    void verify() const {
        if (red(root_)) throw std::logic_error("red root");
        std::size_t n = 0;
        verify(root_,nullptr,nullptr,n);
        if (n != size_) throw std::logic_error("wrong size");
    }
};
