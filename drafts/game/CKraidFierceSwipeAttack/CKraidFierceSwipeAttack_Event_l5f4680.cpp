// CKraidFierceSwipeAttack's unit: an event handler. On a kind-1 event whose source carries the expected
// hash, sends the owner's (+0x8) sub-object at +0x220 one of two randomly chosen ids (UnkSpitSend).
// Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include <stdlib.h>
#include "types.h"

char* fn_71003627d0(char* p0);

__attribute__((visibility("hidden"))) extern u64 g_unk_71726f2d28;
extern u64 g_unk_710164a160;
extern u64 g_unk_710164a168;

struct UnkKfsSourceInner_l5f4680 {
    u8 pad_0x0[0x38];
    u64 hash;
};

struct UnkKfsSource_l5f4680 {
    u8 pad_0x0[0x10];
    UnkKfsSourceInner_l5f4680* field_0x10;
};

struct UnkKfsEvent_l5f4680 {
    s32 kind;
    UnkKfsSource_l5f4680* source;  // 0x8
};

struct UnkKfsOwner_l5f4680 {
    u8 pad_0x0[0x220];
    void* field_0x220;
};

struct UnkKfsAttack_l5f4680 {
    u8 pad_0x0[0x8];
    UnkKfsOwner_l5f4680* owner;  // 0x8
};

// The attack's own expected id, as the step fn_71003627d0 returns it.
inline bool IsExpected(UnkKfsAttack_l5f4680* self, const UnkKfsSourceInner_l5f4680* inner) {
    const u64* expected = reinterpret_cast<u64*>(fn_71003627d0(reinterpret_cast<char*>(self)));
    return inner->hash == *expected;
}

bool fn_71005f4680(UnkKfsAttack_l5f4680* self, const UnkKfsEvent_l5f4680* event) {
    if (event->kind == 1) {
        UnkKfsSourceInner_l5f4680* inner = event->source->field_0x10;
        if (inner->hash == g_unk_71726f2d28 || IsExpected(self, inner)) {
            void* target = self->owner->field_0x220;
            float roll = (rand() & 0x7fff) * (1.0 / 32767.0);
            UnkSpitSend(target, roll < 0.5f ? g_unk_710164a160 : g_unk_710164a168, 0xf4061ff25a2163d6);
        }
    }
    return true;
}
