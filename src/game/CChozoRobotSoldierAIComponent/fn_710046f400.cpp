// Initialisation: runs fn_71003ac8f4, keeps the owner's object at +0x10 when it is a Chozo Robot
// Soldier AI component (null otherwise), points the callback slot at 0x15a0 back at the component
// (with its handler fn_7100474f24), initialises three embedded blocks at 0x27628, 0x27690 and
// 0x276f8 from that object and registers four embedded entries in the list at 0x161c, each initialised
// from its own fixed offset into that object. Returns bit 0 of the first step's result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "reflected/CCharClassChozoRobotSoldierAIComponent.h"
#include "types.h"
#include "game/UnkBossAIComponent.h"

using base::reflection::CClass;

typedef u64 u64_a4 __attribute__((aligned(4)));

struct UnkComponent_46f400 {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkComponent_46f400*)>(vtable[0])(this); }
};

struct UnkSelf_46f400 {
    u8 pad_0x0[0x10];
    UnkComponent_46f400* field_0x10;
    u8 pad_0x18[0x1588];
    UnkSelf_46f400* field_0x15a0;
    void* field_0x15a8;
    u8 pad_0x15b0[0x68];
    u32 field_0x1618;
    u8 pad_0x161c[0x13384];
    CCharClassChozoRobotSoldierAIComponent* field_0x149a0;
    u8 field_0x149a8[1];
    u8 pad_0x149a9[0x6f];
    u8 field_0x14a18[1];
    u8 pad_0x14a19[0x47];
    u8 field_0x14a60[1];
    u8 pad_0x14a61[0x2f];
    u8 field_0x14a90[1];
    u8 pad_0x14a91[0x12b97];
    u8 field_0x27628[1];
    u8 pad_0x27629[0x67];
    u8 field_0x27690[1];
    u8 pad_0x27691[0x67];
    u8 field_0x276f8[1];
};

void fn_7100474f24();
void fn_71002c550c(void* block, u8* source);
void fn_71004649f0(void* entry, u8* source);
void fn_7100468248(void* entry, u8* source);
void fn_71004696bc(void* entry, u8* source);
void fn_710046a1c8(void* entry, u8* source);

static inline void Register(UnkSelf_46f400* self, u8* entry) {
    // Addressed by hand: an array member would be materialised ahead of the first store.
    char* list = reinterpret_cast<char*>(self) + 0x161c;
    u32 index = self->field_0x1618;
    *reinterpret_cast<u64_a4*>(list + ((u64)index << 3)) = reinterpret_cast<u64>(entry);
    self->field_0x1618 = index + 1;
}

// `arg` (x1) reaches the base step untouched in the original (tools/forwarded_args.py).
u32 CChozoRobotSoldierAIComponent_InitAttacksAndQueriesFromCharClass(UnkSelf_46f400* self, void* arg) {
    u32 result = fn_71003ac8f4(reinterpret_cast<UnkBossAIComponent*>(self), arg);
    UnkComponent_46f400* object = self->field_0x10;
    UnkComponent_46f400* component = nullptr;
    if (object && fn_710009d50c(object->vf_0x0(), fn_710046d9e0()))
        component = object;
    self->field_0x149a0 = reinterpret_cast<CCharClassChozoRobotSoldierAIComponent*>(component);
    self->field_0x15a0 = self;
    self->field_0x15a8 = reinterpret_cast<void*>(fn_7100474f24);
    fn_71002c550c(self->field_0x27628, reinterpret_cast<u8*>(&self->field_0x149a0->oShootingPositionQuerySystemDef));
    fn_71002c550c(self->field_0x27690,
                  reinterpret_cast<u8*>(&self->field_0x149a0->oSelectedShootingPositionQuerySystemDef));
    fn_71002c550c(self->field_0x276f8,
                  reinterpret_cast<u8*>(&self->field_0x149a0->oNoPathFoundShootingPositionQuerySystemDef));
    Register(self, self->field_0x149a8);
    fn_71004649f0(self->field_0x149a8,
                  reinterpret_cast<u8*>(&self->field_0x149a0->oChozoRobotSoldierCannonShotAttackDef));
    Register(self, self->field_0x14a18);
    fn_7100468248(self->field_0x14a18,
                  reinterpret_cast<u8*>(&self->field_0x149a0->oChozoRobotSoldierDashSlashAttackDef));
    Register(self, self->field_0x14a60);
    fn_71004696bc(self->field_0x14a60,
                  reinterpret_cast<u8*>(&self->field_0x149a0->oChozoRobotSoldierDisruptionFieldAttackDef));
    Register(self, self->field_0x14a90);
    fn_710046a1c8(self->field_0x14a90,
                  reinterpret_cast<u8*>(&self->field_0x149a0->oChozoRobotSoldierUppercutAttackDef));
    return result & 1;
}
