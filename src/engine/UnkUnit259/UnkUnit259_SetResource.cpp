// Unit 259 of tools/tu_map.py (0x71001c6960-0x71001d948c): setting the counted resource held at
// +0x317ac98 of a large engine object, and caching it at +0x317aca0 converted by fn_71001b363c when
// it is of the class fn_71001b122c describes (null otherwise).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU239.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkCountedObject259 : ReflectedObject {
    u8 pad_0x8[0x4c];
    s32 ref_count;  // 0x54, as base::core::CAsset's
};

struct UnkResourceSlot259 {
    UnkCountedObject259* resource;
    void* converted;
};

struct UnkGraphicsSystem259 {
    u8 pad_0x0[0x317ac98];
    UnkResourceSlot259 field_0x317ac98;
};

void fn_71001d5434(char* self, UnkCountedObject259* const* source) {
    UnkResourceSlot259* slot = &reinterpret_cast<UnkGraphicsSystem259*>(self)->field_0x317ac98;
    UnkCountedObject259* p = *source;
    if (slot->resource != p) {
        if (p)
            ++p->ref_count;
        UnkCountedObject259* old = slot->resource;
        if (old && --old->ref_count == 0)
            fn_710001737c(reinterpret_cast<base::core::CAsset*>(old));
        slot->resource = p;
    }
    void* converted;
    if (p)
        converted = fn_71001b363c(fn_710009d50c(p->refl_GetDynamicClass(), fn_71001b122c()) ? p : nullptr);
    else
        converted = nullptr;
    slot->converted = converted;
}
