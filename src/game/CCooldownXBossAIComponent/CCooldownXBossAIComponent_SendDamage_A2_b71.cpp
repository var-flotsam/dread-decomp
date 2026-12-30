// CCooldownXBossAIComponent's unit (tools/tu_map.py unit 754): when the owner (+0x30) has the component at
// +0x1b8, builds a damage request (fn_71008c0c74) of value 500 (fn_71008c1538) with the unit's static string
// id at +0xb8 and hands it to that component (virtual 0x188); always returns true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkDamageRequest_71008c0c74.h"
#include "game/UnkTU1370.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71726d8738 __attribute__((visibility("hidden")));

struct UnkRequest;

struct UnkCooldownTarget_A2_b71 {
    void** vtable;
    void vf_0x188(UnkDamageRequest_71008c0c74* request) {
        reinterpret_cast<void (*)(UnkCooldownTarget_A2_b71*, UnkDamageRequest_71008c0c74*)>(vtable[0x188 / 8])(
            this, request);
    }
};

struct UnkCooldownOwner_A2_b71 {
    u8 pad_0x0[0x1b8];
    UnkCooldownTarget_A2_b71* field_0x1b8;
};

struct UnkCooldownAI_A2_b71 {
    u8 pad_0x0[0x30];
    UnkCooldownOwner_A2_b71* owner;  // 0x30
};

bool fn_71004d473c(UnkCooldownAI_A2_b71* self) {
    if (self->owner->field_0x1b8) {
        UnkDamageRequest_71008c0c74 request;
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), 500.0f);
        request.damage_id() = g_unk_71726d8738;
        self->owner->field_0x1b8->vf_0x188(&request);
    }
    return true;
}
