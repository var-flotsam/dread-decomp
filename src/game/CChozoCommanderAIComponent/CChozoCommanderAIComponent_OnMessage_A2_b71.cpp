// CChozoCommanderAIComponent's unit (tools/tu_map.py unit 665): a message handler. Message 0x12 sends the
// owner's (+0x30, fn_7100d7c990) component at +0x1b8 a damage request (fn_71008c0c74) flagged at +0x21,
// with the tunable's value (+0xac of g_tunable_char_class_attack_component, fn_71008c1538) and the unit's static string id
// at +0xb8 (virtual 0x188); message 0x2a clears the byte at +0x15d06 and calls fn_71004546e0. Always
// returns true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCharClassAttackComponent.h"
#include "game/DamageRequest.h"
#include "game/UnkActor.h"
#include "game/UnkChozoCommanderAI.h"
#include "game/UnkTU1370.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71726c9500 __attribute__((visibility("hidden")));

struct UnkRequest;
struct UnkStruct_71008c0c74;
struct UnkBase_71003cc474;

struct UnkCommanderRequest_A2_b71 {
    u8 raw[0x100];

    UnkCommanderRequest_A2_b71() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkCommanderRequest_A2_b71() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
    DamageRequest& Damage() { return *reinterpret_cast<DamageRequest*>(raw); }
};

struct UnkCommanderTarget_A2_b71 {
    void** vtable;
    void vf_0x188(UnkCommanderRequest_A2_b71* request) {
        reinterpret_cast<void (*)(UnkCommanderTarget_A2_b71*, UnkCommanderRequest_A2_b71*)>(vtable[0x188 / 8])(
            this, request);
    }
};

struct UnkCommanderMessage_A2_b71 {
    u8 pad_0x0[0x8];
    s32 id;  // 0x8
};

struct UnkTunables_71004550f0 {
    u8 pad_0x0[0xac];
    f32 field_0xac;  // 0xac
};

bool fn_71004550f0(UnkCommanderAI_A2_b71* self, UnkCommanderMessage_A2_b71* message) {
    switch (message->id) {
    case 0x2a:
        self->field_0x15d06 = false;
        fn_71004546e0(self);
        break;
    case 0x12: {
        UnkActor* actor = fn_7100d7c990(self->owner);
        if (actor && actor->field_0x1b8) {
            UnkCommanderRequest_A2_b71 request;
            request.Damage().field_0x21 = true;
            fn_71008c1538(reinterpret_cast<UnkRequest*>(&request),
                          reinterpret_cast<const UnkTunables_71004550f0&>(g_tunable_char_class_attack_component).field_0xac);
            request.Damage().damage_id = g_unk_71726c9500;
            static_cast<UnkCommanderTarget_A2_b71*>(actor->field_0x1b8)->vf_0x188(&request);
        }
        break;
    }
    }
    return true;
}
