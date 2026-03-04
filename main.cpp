#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "rubberish.h"

struct Node : GCObject {
    std::string name;
    std::vector<Node *> children;

    explicit Node(std::string name) : name(std::move(name)) {
    }

    void mark_children() override {
        for (const auto child: children)
            GC::mark(child);
    }

    ~Node() override {
        std::cout << "Releasing " << name << std::endl;
    }
};

int main() {
    auto gc = GC();
    auto a = gc.alloc<Node>("A");
    auto b = gc.alloc<Node>("B");
    auto c = gc.alloc<Node>("C");
    auto d = gc.alloc<Node>("D");
    auto e = gc.alloc<Node>("E");
    auto f = gc.alloc<Node>("F");
    gc.set_root(a);
    a->children = {b, c};
    b->children = {d};
    d->children = {a};
    e->children = {c, f};
    f->children = {d, e};
    gc.collect(); // E and F are collected here
    std::cout << "Collected" << std::endl;
}
