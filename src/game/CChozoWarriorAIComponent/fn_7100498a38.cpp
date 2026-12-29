// Initialisation: runs fn_71003ac8f4, keeps the owner's object at +0x10 when it is a Chozo Warrior
// AI component (null otherwise) and registers three embedded entries in the list at 0x161c, each
// one initialised from its own fixed offset into that component. Returns bit 0 of the first
// step's result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "reflected/CCharClassChozoWarriorAIComponent.h"
#include "types.h"
#include "game/UnkBossAIComponent.h"

using base::reflection::CClass;

typedef u64 u64_a4 __attribute__((aligned(4)));

struct UnkComponent_498a38 {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkComponent_498a38*)>(vtable[0])(this); }
};

struct UnkSelf_498a38 {
    u8 pad_0x0[0x10];
    UnkComponent_498a38* field_0x10;
    u8 pad_0x18[0x1600];
    u32 field_0x1618;
    u8 pad_0x161c[0x133b4];
    CCharClassChozoWarriorAIComponent* field_0x149d0;
    u8 pad_0x149d8[0x58];
    u8 field_0x14a30[1];
    u8 pad_0x14a31[0x47];
    u8 field_0x14a78[1];
    u8 pad_0x14a79[0x67];
    u8 field_0x14ae0[1];
};

void fn_7100494c30(void* entry, u8* source);
void fn_7100495474(void* entry, u8* source);
void fn_710049418c(void* entry, u8* source);

static inline void Register(UnkSelf_498a38* self, u8* entry) {
    // Addressed by hand: an array member would be materialised ahead of the first store.
    char* list = reinterpret_cast<char*>(self) + 0x161c;
    u32 index = self->field_0x1618;
    *reinterpret_cast<u64_a4*>(list + ((u64)index << 3)) = reinterpret_cast<u64>(entry);
    self->field_0x1618 = index + 1;
}

// `arg` (x1) reaches the base step untouched in the original (tools/forwarded_args.py).
bool fn_7100498a38(UnkSelf_498a38* self, void* arg) {
    u32 result = fn_71003ac8f4(reinterpret_cast<UnkBossAIComponent*>(self), arg);
    UnkComponent_498a38* object = self->field_0x10;
    UnkComponent_498a38* component = nullptr;
    if (object && fn_710009d50c(object->vf_0x0(), fn_7100496fbc()))
        component = object;
    self->field_0x149d0 = reinterpret_cast<CCharClassChozoWarriorAIComponent*>(component);
    Register(self, self->field_0x14a30);
    fn_7100494c30(self->field_0x14a30, reinterpret_cast<u8*>(&self->field_0x149d0->oChozoWarriorGlaiveSpinAttackDef));
    Register(self, self->field_0x14a78);
    fn_7100495474(self->field_0x14a78,
                  reinterpret_cast<u8*>(&self->field_0x149d0->oChozoWarriorGlaiveWalljumpAttackDef));
    Register(self, self->field_0x14ae0);
    fn_710049418c(self->field_0x14ae0,
                  reinterpret_cast<u8*>(&self->field_0x149d0->oChozoWarriorDeflectorShieldAttackDef));
    return result & 1;
}
