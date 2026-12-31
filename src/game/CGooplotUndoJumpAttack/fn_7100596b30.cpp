// CGooplotUndoJumpAttack unit (tools/tu_map.py): whether the undo jump can start. The jump attack's check
// (fn_71005944e8) must pass; when the owner's AI component (+0x240) is a CGooplotAIComponent, it also needs
// the word at +0x14808 set and jumps left (+0x147f8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkGooplotJump_ovb0123;
bool CGooplotJumpAttack_CanStart(UnkGooplotJump_ovb0123* self, void* arg, u32 mode);

struct UnkGooplotAI_l596b30 {
    void** vtable;
    u8 pad_0x8[0x147f8 - 0x8];
    s32 jumps;  // 0x147f8
    u8 pad_0x147fc[0x14808 - 0x147fc];
    s32 field_0x14808;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkGooplotAI_l596b30*)>(vtable[0])(this);
    }
};

struct UnkGooplotUndoJump_l596b30 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
};

// The actor's AI component when it is a CGooplotAIComponent, otherwise null.
static inline UnkGooplotAI_l596b30* GooplotAI(UnkActor* actor) {
    UnkGooplotAI_l596b30* ai = static_cast<UnkGooplotAI_l596b30*>(actor->field_0x240);
    if (ai && fn_710009d50c(ai->vf_0x0(), fn_71005996a0()))
        return ai;
    return nullptr;
}

// The jump attack's check; its answer is read as a byte's low bit here.
static inline u8 CanStartJump(UnkGooplotUndoJump_l596b30* self, void* arg, u32 mode) {
    auto* check = reinterpret_cast<u8 (*)(UnkGooplotJump_ovb0123*, void*, u32)>(CGooplotJumpAttack_CanStart);
    return check(reinterpret_cast<UnkGooplotJump_ovb0123*>(self), arg, mode) & 1;
}

bool fn_7100596b30(UnkGooplotUndoJump_l596b30* self, void* arg, u32 mode) {
    u8 ok = CanStartJump(self, arg, mode);
    if (ok & 1) {
        if (UnkGooplotAI_l596b30* ai = GooplotAI(self->owner))
            return (ai->field_0x14808 != 0) & (ai->jumps > 0);
    }
    return ok;
}
