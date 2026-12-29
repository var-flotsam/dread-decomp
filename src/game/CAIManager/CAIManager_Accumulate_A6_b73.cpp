// CAIManager's unit (tools/tu_map.py; the name from reflection): after fn_7100dada0c, when the
// object at +0x118 has something at +0x10, walk the packed list at +8 (u32 count, then the
// pointers from +0xc). Each non-null entry is held (count at +8) while its object at +0x10 is
// tested with fn_710110c83c; a hit adds `delta` to the float at +0x120. Dropping the last hold
// calls the entry's slot 0x10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEmmyRegistry_b55.h"
#include "game/UnkTU2702.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

namespace {

struct UnkHeldEntry_A6b73 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 refs;     // 0x8
    void* object;  // 0x10
};

}  // namespace

void fn_7100dada0c(char* self);

void fn_7100dad940(char* manager, float delta) {
    fn_7100dada0c(manager);
    auto* self = reinterpret_cast<UnkEmmyRegistry_b55*>(manager);
    WeakHandle* handle = self->field_0x118;
    if (!handle || !handle->target)
        return;
    u64 bytes = (u64)self->field_0x8.count * 8;
    asm("" : "+r"(bytes));  // the original counts the byte size down
    if (!bytes)
        return;
    UnkHeldEntry_A6b73** it = reinterpret_cast<UnkHeldEntry_A6b73**>(self->field_0x8.storage);
    for (; bytes; ++it, bytes -= 8) {
        UnkHeldEntry_A6b73* e = *it;
        if (!e)
            continue;
        ++e->refs;
        if (e->object && fn_710110c83c(e->object))
            self->field_0x120 += delta;
        if (--*reinterpret_cast<s32*>(&e->refs) == 0)
            e->vf_0x10();
    }
}
