// Initialisation: runs fn_71003ac8f4, keeps the owner's object at +0x10 when it is a Cooldown
// X-boss AI component (null otherwise) and registers five embedded entries in the list at 0x161c,
// each one initialised from its own fixed offset into that component. Returns bit 0 of the
// first step's result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "reflected/CCharClassCooldownXBossAIComponent.h"
#include "types.h"
#include "game/UnkBossAIComponent.h"

using base::reflection::CClass;

typedef u64 u64_a4 __attribute__((aligned(4)));

struct UnkComponent_4d0344 {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkComponent_4d0344*)>(vtable[0])(this); }
};

struct UnkSelf_4d0344 {
    u8 pad_0x0[0x10];
    UnkComponent_4d0344* field_0x10;
    u8 pad_0x18[0x1600];
    u32 field_0x1618;
    // Pointers stored from 4-byte alignment.
    u64_a4 field_0x161c[1];
    u8 pad_0x1624[0x1337c];
    CCharClassCooldownXBossAIComponent* field_0x149a0;
    u8 field_0x149a8[1];
    u8 pad_0x149a9[0x787];
    u8 field_0x15130[1];
    u8 pad_0x15131[0x34f];
    u8 field_0x15480[1];
    u8 pad_0x15481[0x8f];
    u8 field_0x15510[1];
    u8 pad_0x15511[0x97];
    u8 field_0x155a8[1];
};

void fn_71004c3604(void* entry, u8* source);
void fn_71004c6564(void* entry, u8* source);
void fn_71004c987c(void* entry, u8* source);
void fn_71004cb4f4(void* entry, u8* source);
void fn_71004c26ec(void* entry, u8* source);

static inline void Register(UnkSelf_4d0344* self, u8* entry) {
    // Addressed by hand: an array member would be materialised ahead of the first store.
    char* list = reinterpret_cast<char*>(self) + 0x161c;
    u32 index = self->field_0x1618;
    *reinterpret_cast<u64_a4*>(list + ((u64)index << 3)) = reinterpret_cast<u64>(entry);
    self->field_0x1618 = index + 1;
}

// `arg` (x1) reaches the base step untouched in the original (tools/forwarded_args.py).
u32 CCooldownXBossAIComponent_InitAttacksFromCharClass(UnkSelf_4d0344* self, void* arg) {
    u32 result = fn_71003ac8f4(reinterpret_cast<UnkBossAIComponent*>(self), arg);
    UnkComponent_4d0344* object = self->field_0x10;
    UnkComponent_4d0344* component = nullptr;
    if (object && fn_710009d50c(object->vf_0x0(), fn_71004cde00()))
        component = object;
    self->field_0x149a0 = reinterpret_cast<CCharClassCooldownXBossAIComponent*>(component);
    Register(self, self->field_0x149a8);
    fn_71004c3604(self->field_0x149a8, reinterpret_cast<u8*>(&self->field_0x149a0->oCooldownXBossLavaCarpetAttackDef));
    Register(self, self->field_0x15130);
    fn_71004c6564(self->field_0x15130, reinterpret_cast<u8*>(&self->field_0x149a0->oCooldownXBossLavaDropsAttackDef));
    Register(self, self->field_0x15480);
    fn_71004c987c(self->field_0x15480, reinterpret_cast<u8*>(&self->field_0x149a0->oCooldownXBossReaperAttackDef));
    Register(self, self->field_0x15510);
    fn_71004cb4f4(self->field_0x15510, reinterpret_cast<u8*>(&self->field_0x149a0->oCooldownXBossWindTunnelAttackDef));
    Register(self, self->field_0x155a8);
    fn_71004c26ec(self->field_0x155a8, reinterpret_cast<u8*>(&self->field_0x149a0->oCooldownXBossLaserBiteAttackDef));
    return result & 1;
}
