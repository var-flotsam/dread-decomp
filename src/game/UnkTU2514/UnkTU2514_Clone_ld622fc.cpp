// Unit 2514 (the COMPOUND2D collision shape): clones the shape: a new 0xd0-byte compound (the shape base's
// constructor, then the unit's vtable) that refers to the same children, up to four of them in inline
// storage.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/logic/collision/CShape.h"
#include "types.h"

extern void* g_unk_7101aa8ad0[];

struct UnkChildShape2D;

// A list of up to four children in inline storage (4-byte aligned, right after the count).
struct UnkChildShapeList_ld622fc {
    u32 count;
    u32 storage[8];

    UnkChildShape2D** Data() { return reinterpret_cast<UnkChildShape2D**>(storage); }
    UnkChildShape2D* const* Data() const { return reinterpret_cast<UnkChildShape2D* const*>(storage); }

    void Append(const UnkChildShapeList_ld622fc& other) {
        const u32 n = other.count;
        for (u32 i = 0; i < n; ++i) {
            new (&Data()[i]) UnkChildShape2D*(other.Data()[i]);
            count = i + 1;
        }
    }
};

struct UnkCompoundShape2D_ld622fc {
    void** vtable;
    u8 base_0x8[0xa0];                   // the shape base, built by fn_7100d6bfd8
    UnkChildShapeList_ld622fc children;  // 0xa8

    UnkCompoundShape2D_ld622fc(const UnkCompoundShape2D_ld622fc& other) {
        fn_7100d6bfd8(this);
        vtable = &g_unk_7101aa8ad0[2];
        children.count = 0;
        children.Append(other.children);
    }
};
static_assert(sizeof(UnkCompoundShape2D_ld622fc) == 0xd0, "UnkCompoundShape2D layout");

UnkCompoundShape2D_ld622fc* fn_7100d622fc(const UnkCompoundShape2D_ld622fc* self) {
    return new UnkCompoundShape2D_ld622fc(*self);
}
