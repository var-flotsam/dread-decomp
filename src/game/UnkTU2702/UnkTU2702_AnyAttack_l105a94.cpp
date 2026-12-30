// Unit 2702 (hint CAIComponent): runs every attack check of the AI's list on a query built from the
// AI's attack parameters and reports whether any of them held.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkObject_71002c6f80.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

struct UnkCheckAttack_l105a94 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual bool vf_0x58(UnkObject_71002c6f80* query, u32 mode);
};

// The attacks: a count followed directly by the pointers, on a four-byte boundary.
#pragma pack(push, 4)
struct UnkCheckAttackList_l105a94 {
    u32 count;
    u8 items[8];  // raw storage

    UnkCheckAttack_l105a94** begin() { return reinterpret_cast<UnkCheckAttack_l105a94**>(items); }
    UnkCheckAttack_l105a94** end() { return begin() + count; }
};
#pragma pack(pop)

struct UnkCheckAI_l105a94 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1108];
    u32 mode;  // 0x1140
    u8 pad_0x1144[0x24];
    u8 params[0x4b0];  // 0x1168, the attack parameters
    UnkCheckAttackList_l105a94 attacks;  // 0x1618
};
static_assert(__builtin_offsetof(UnkCheckAI_l105a94, attacks) == 0x1618, "layout");

bool fn_7101105a94(UnkCheckAI_l105a94* self) {
    // The query an attack check takes.
    UnkObject_71002c6f80 query(self->owner, self->params);
    bool any = false;
    for (UnkCheckAttack_l105a94** it = self->attacks.begin(); it != self->attacks.end(); ++it)
        any |= (*it)->vf_0x58(&query, self->mode);
    return any;
}
