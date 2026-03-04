#pragma once

class GCObject {
    GCObject *next = nullptr;
    bool marked = false;

public:
    friend class GC;

    friend void gc_mark(GCObject *obj);

    virtual ~GCObject() noexcept = default;

    virtual void mark_children() = 0;
};

inline void gc_mark(GCObject *obj) {
    if (!obj || obj->marked) return;
    obj->marked = true;
    obj->mark_children();
}

class GC {
    GCObject *head = nullptr;
    GCObject *root = nullptr;

public:
    void set_root(GCObject *root_) {
        root = root_;
    }

    template<typename T, typename... Args>
    T *alloc(Args &&... args) {
        auto *obj = new T(std::forward<Args>(args)...);
        const auto ptr = static_cast<GCObject *>(obj);
        ptr->next = head;
        head = ptr;
        return obj;
    }

    void collect() {
        gc_mark(root);
        GCObject **curr = &head;
        while (*curr) {
            if (!(*curr)->marked) {
                const GCObject *unreached = *curr;
                *curr = unreached->next;
                delete unreached;
            } else {
                (*curr)->marked = false;
                curr = &(*curr)->next;
            }
        }
    }

    ~GC() {
        const GCObject *curr = head;
        while (curr) {
            const GCObject *next = curr->next;
            delete curr;
            curr = next;
        }
    }
};
