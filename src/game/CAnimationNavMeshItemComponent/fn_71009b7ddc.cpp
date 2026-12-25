// Creates a child object (0x110 bytes), constructed with its index in the owner's child array, and
// appends it to that array of owning pointers. Four copies, one per owner type, each with its own
// child constructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CNavMeshItemStage.h"

struct UnkChild_9b7ddc {
    virtual void vf0();
    virtual void vf8();
    virtual void Delete();
};

// Owns its object: moving leaves the source empty, destroying deletes it.
struct UnkOwnedPtr_9b7ddc {
    UnkChild_9b7ddc* ptr;

    explicit UnkOwnedPtr_9b7ddc(UnkChild_9b7ddc* p) : ptr(p) {}
    UnkOwnedPtr_9b7ddc(UnkOwnedPtr_9b7ddc&& other) : ptr(other.Release()) {}
    UnkChild_9b7ddc* Release() {
        UnkChild_9b7ddc* p = ptr;
        ptr = nullptr;
        return p;
    }
    ~UnkOwnedPtr_9b7ddc() {
        UnkChild_9b7ddc* p = ptr;
        ptr = nullptr;
        if (p)
            p->Delete();
    }
};

struct UnkOwnedPtrVector {
    UnkOwnedPtr_9b7ddc* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    // A capacity that doesn't grow past the count (no step) hangs, as CRntVector::PushBack does.
    // Pointers are stored bitwise: the original reloads `count` after each store.
    inline void PushBack(UnkChild_9b7ddc* child) {
        u32 n = count;
        u32 old_capacity = capacity;
        u32 new_capacity = old_capacity;
        if (old_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        UnkOwnedPtr_9b7ddc* p;
        if (old_capacity < new_capacity) {
            p = static_cast<UnkOwnedPtr_9b7ddc*>(allocator->Allocate((u64)new_capacity * sizeof(UnkOwnedPtr_9b7ddc), 8, flags));
            if (data) {
                UnkOwnedPtr_9b7ddc* src = data;
                UnkOwnedPtr_9b7ddc* dst = p;
                for (u32 i = 0; i < count; ++i, ++src, ++dst) {
                    UnkChild_9b7ddc* moved = src->Release();
                    __builtin_memcpy(dst, &moved, sizeof(UnkOwnedPtr_9b7ddc));
                    src->~UnkOwnedPtr_9b7ddc();
                }
                allocator->Free(data);
            }
            n = count;
            data = p;
            capacity = new_capacity;
        } else {
            p = data;
        }
        __builtin_memcpy(&p[n], &child, sizeof(UnkOwnedPtr_9b7ddc));
        ++count;
    }
};

struct UnkChildOwner {
    u8 field_0x0[0x148];
    UnkOwnedPtrVector children;
};

template <void (*Construct)(UnkChild_9b7ddc*, u32, void*, UnkChildOwner*)>
static inline void AddChild(UnkChildOwner* self, void* arg) {
    UnkChild_9b7ddc* child = static_cast<UnkChild_9b7ddc*>(AllocateObject(0x110, 5));
    Construct(child, self->children.count, arg, self);
    self->children.PushBack(child);
}

void fn_71009b88e0(UnkChild_9b7ddc* self, u32 index, void* arg, UnkChildOwner* owner);
void fn_71009bd530(UnkChild_9b7ddc* self, u32 index, void* arg, UnkChildOwner* owner);
void fn_71009c734c(UnkChild_9b7ddc* self, u32 index, void* arg, UnkChildOwner* owner);

void fn_71009b7ddc(UnkChildOwner* self, void* arg) {
    AddChild<fn_71009b88e0>(self, arg);
}

void fn_71009bce64(UnkChildOwner* self, void* arg) {
    AddChild<fn_71009bd530>(self, arg);
}

void fn_71009bf9a8(UnkChildOwner* self, void* arg) {
    AddChild<fn_71009c5a24>(self, arg);
}

void fn_71009c6fa4(UnkChildOwner* self, void* arg) {
    AddChild<fn_71009c734c>(self, arg);
}
