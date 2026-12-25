// CCharClassSceneModelAnimationComponent unit (tools/tu_map.py): the 0x50-byte entries that fn_71009f26a0
// destroys (CCharClassSceneModelAnimationComponent_b50.cpp spells their layout): their default constructor
// (fn_71009f2814: empty string ids, no object, no deleter) and the array reserve (fn_71009f24c0) that moves
// each entry (string ids, owned object, std::function deleter) into the new storage and destroys the old one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/CCharClassSceneModelAnimationComponent.h"
#include "types.h"

struct UnkEntry_b50a5;

// A string id as the entry's constructors build it: null, then the pool's empty string (the pool
// created first when missing); a move leaves the empty string behind.
struct UnkEntryId_b0129 {
    base::global::StringPoolEntry* data;

    UnkEntryId_b0129() {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
    UnkEntryId_b0129(UnkEntryId_b0129&& other) : data(other.data) { other.data = &g_string_pool->empty; }
};

struct UnkEntry_b0129 {
    UnkEntryId_b0129 id0;
    UnkEntryId_b0129 id1;
    void* object;
    u8 unk_0x18[0x8];
    std::function<void(void*)> deleter;

    UnkEntry_b0129() : object(nullptr) {}
    UnkEntry_b0129(UnkEntry_b0129&& other)
        : id0(static_cast<UnkEntryId_b0129&&>(other.id0)), id1(static_cast<UnkEntryId_b0129&&>(other.id1)),
          object(Take(other.object)), deleter(static_cast<std::function<void(void*)>&&>(other.deleter)) {}

    static void* Take(void*& p) {
        void* moved = p;
        p = nullptr;
        return moved;
    }
};
static_assert(sizeof(UnkEntry_b0129) == 0x50, "entry size");

void fn_71009f24c0(base::global::CRntVector<UnkEntry_b0129>* self, u32 n) {
    if (self->capacity < n) {
        UnkEntry_b0129* p =
            static_cast<UnkEntry_b0129*>(self->allocator->Allocate((u64)n * sizeof(UnkEntry_b0129), 8, self->flags));
        if (UnkEntry_b0129* old = self->data) {
            u64 j = 0;
            for (u32 i = 0; i < self->count; ++i, ++j) {
                new (&p[j]) UnkEntry_b0129(static_cast<UnkEntry_b0129&&>(old[j]));
                fn_71009f26a0(reinterpret_cast<UnkEntry_b50a5*>(&old[j]));
            }
            self->allocator->Free(self->data);
        }
        self->data = p;
        self->capacity = n;
    }
}

__attribute__((flatten)) void fn_71009f2814(UnkEntry_b0129* self) {
    new (self) UnkEntry_b0129;
}
