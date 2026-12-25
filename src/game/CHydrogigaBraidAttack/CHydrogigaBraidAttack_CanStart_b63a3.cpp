// CHydrogigaBraidAttack's unit (tools/tu_map.py unit 875): fn_71005b3c00. True when the base test
// (fn_71005b2ec4) holds and, if the owner has a CHydrogigaAIComponent (+0x240) and a target with a
// helper (+0x208): its flag at +0x149b8 is set and the helper holds the target neither way
// (fn_71009e6f9c, fn_71009e6434).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CHydrogigaAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU1501.h"
#include "types.h"

struct UnkHelper;

struct UnkHydrogigaBraidAttack_b63a3 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
};
struct UnkHydrogigaAttack_b63a3;

struct UnkHydrogigaAICast_b63a3 {
    void** vtable;
    u8 pad_0x8[0x149b8 - 0x8];
    bool field_0x149b8;
    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkHydrogigaAICast_b63a3*)>(vtable[0])(this);
    }
};

// `arg` and `mode` (x1, w2) reach the base check untouched in the original (tools/forwarded_args.py).
bool fn_71005b3c00(UnkHydrogigaBraidAttack_b63a3* self, void* arg, u32 mode) {
    if (!fn_71005b2ec4(reinterpret_cast<UnkHydrogigaAttack_b63a3*>(self), arg, mode))
        return false;
    auto* ai = static_cast<UnkHydrogigaAICast_b63a3*>(self->owner->field_0x240);
    if (ai && !fn_710009d50c(ai->vf_0x0(), fn_71005ba098()))
        ai = nullptr;
    UnkActor* target = fn_7100d7c990(self->owner);
    auto* helper = target ? static_cast<UnkHelper*>(target->field_0x208) : nullptr;
    if (!ai || !helper)
        return true;
    if (!ai->field_0x149b8)
        return false;
    if (fn_71009e6f9c(helper))
        return false;
    return !fn_71009e6434(helper);
}
