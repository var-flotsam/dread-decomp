// navmesh::SNavMeshPath: copy assignment of a counted array of up to 250 path points (0x120 bytes each, from
// +0x4): assigns the points both arrays hold, copy-constructs the rest and takes the count over.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkNavMeshPath.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "types.h"

struct UnkPayload_l2ae2f0 {
    u64 unk_0x0[0x20];

    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
    const UnkObject_0x100* Object() const { return reinterpret_cast<const UnkObject_0x100*>(this); }

    UnkPayload_l2ae2f0(const UnkPayload_l2ae2f0& other) { fn_71002b58c0(Object(), other.Object()); }
    UnkPayload_l2ae2f0& operator=(const UnkPayload_l2ae2f0& other) {
        fn_71002b5c90(Object(), other.Object());
        return *this;
    }
};

#pragma pack(push, 1)
struct UnkPointId_l2ae2f0 {
    u16 field_0x0;
    u8 field_0x2;
};
#pragma pack(pop)

struct UnkPointFlags_l2ae2f0 {
    u8 field_0x0;
    u8 field_0x1;
};

#pragma pack(push, 4)
struct UnkPoint_l2ae2f0 {
    void** vtable;
    UnkPointId_l2ae2f0 id;  // 0x8
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    UnkPayload_l2ae2f0 field_0x18;
    UnkPointFlags_l2ae2f0 flags;  // 0x118
    u8 pad_0x11a[6];

    UnkPoint_l2ae2f0(const UnkPoint_l2ae2f0& other)
        : vtable(g_unk_7101a21120 + 2), id(other.id), field_0xc(other.field_0xc), field_0x10(other.field_0x10),
          field_0x14(other.field_0x14), field_0x18(other.field_0x18), flags(other.flags) {}
    UnkPoint_l2ae2f0& operator=(const UnkPoint_l2ae2f0& other) {
        id = other.id;
        field_0xc = other.field_0xc;
        field_0x10 = other.field_0x10;
        field_0x14 = other.field_0x14;
        field_0x18 = other.field_0x18;
        flags = other.flags;
        return *this;
    }
};

struct UnkPointArray_l2ae2f0 {
    u32 count;
    u8 storage[250 * sizeof(UnkPoint_l2ae2f0)];  // 0x4, the points, constructed as they are added

    UnkPoint_l2ae2f0* data() { return reinterpret_cast<UnkPoint_l2ae2f0*>(storage); }
    const UnkPoint_l2ae2f0* data() const { return reinterpret_cast<const UnkPoint_l2ae2f0*>(storage); }

    // Copies `point` into the next free entry.
    void PushBack(const UnkPoint_l2ae2f0& point) {
        new (&data()[count]) UnkPoint_l2ae2f0(point);
        count++;
    }
};
#pragma pack(pop)
static_assert(sizeof(UnkPoint_l2ae2f0) == 0x120, "UnkPoint_l2ae2f0 layout");
static_assert(__builtin_offsetof(UnkPoint_l2ae2f0, flags) == 0x118, "UnkPoint_l2ae2f0 layout");

void* fn_71002ae2f0(void* to, const void* from) {
    auto* self = static_cast<UnkPointArray_l2ae2f0*>(to);
    auto* other = static_cast<const UnkPointArray_l2ae2f0*>(from);
    if (self != other) {
        if (self->count > other->count) {
            for (u64 i = 0; i < other->count; i++)
                self->data()[i] = other->data()[i];
        } else {
            for (u64 i = 0; i < self->count; i++)
                self->data()[i] = other->data()[i];
        }
        for (u32 i = self->count; i < other->count; i++)
            self->PushBack(other->data()[i]);
        self->count = other->count;
    }
    return self;
}
