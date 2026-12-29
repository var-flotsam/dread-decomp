#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkSndNode_l102a40.h"
#include "types.h"

template <class K>
struct UnkSndMap_l102a40 {
    typedef UnkSndNode_l102a40<K> Node;

    base::IAllocator* allocator;  // 0x0
    u32 flags;                      // 0x8
    u32 count;                      // 0xc
    Node** buckets;                 // 0x10
    u32 used;                       // 0x18
    u32 bucket_count;               // 0x1c
    u8 pad_0x20[0x18];
    Node* tail;  // 0x38
    Node* head;  // 0x40

    Node** BucketOf(K key) {
        if (!used)
            return nullptr;
        return static_cast<u32>(key) % bucket_count + buckets;
    }

    static Node* FindIn(Node** bucket, K key) {
        if (!bucket)
            return nullptr;
        Node* n = *bucket;
        for (; n; n = n->chain) {
            if (n->key == key)
                break;
        }
        return n;
    }

    Node* Find(K key) { return FindIn(BucketOf(key), key); }

    bool Contains(K key) { return Find(key) != nullptr; }

    void* At(K key) {
        Node* n = *BucketOf(key);
        while (n->key != key)
            n = n->chain;
        return n->value;
    }

    void Add(const K& key) {
        Node** bucket = used ? static_cast<u32>(key) % bucket_count + buckets : nullptr;
        Node* old_head = *bucket;
        Node* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (n) {
            n->key = key;
            n->value = nullptr;
            n->next = nullptr;
            n->prev = nullptr;
            n->chain = nullptr;
        }
        n->chain = old_head;
        *bucket = n;
        Node** link = &head;
        if (!*link) {
            *link = n;
        } else if (tail) {
            n->Prev() = tail;
            link = &tail->next;
            *link = n;
        }
        tail = n;
        ++count;
    }
};
static_assert(sizeof(UnkSndMap_l102a40<u32>) == 0x48, "layout");
