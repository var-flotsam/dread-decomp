// CHydrogigaAIComponent's unit (tools/tu_map.py): fills a damage request after the base attack's
// (fn_7101105c90), then marks it (+0xc8 = 1) when the name the owner's collision container (+0x2a0)
// gives the request's source (+0x98), or the source's own id (+0x20), is one of the unit's five ids at
// g_unk_71726eb430 (the first against ids 1 and 0, the second against ids 4, 2 and 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCollisionComponent.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::global::CStrId;

// Declared as src/game/CKraidAIComponent/CKraidAIComponent_2.cpp does.
struct UnkKraidAI2;
struct UnkKraidRequest;

struct UnkCollisionContainer;

extern CStrId g_unk_71726eb430[5] __attribute__((visibility("hidden")));

struct UnkHydrogigaSource_A3_b64 {
    u8 pad_0x0[0x20];
    CStrId id;
};

struct UnkHydrogigaRequest_A3_b64 {
    u8 pad_0x0[0x98];
    UnkHydrogigaSource_A3_b64* source;
    u8 pad_0xa0[0xc8 - 0xa0];
    u32 field_0xc8;
};

struct UnkHydrogigaOwner2_A3_b64 {
    u8 pad_0x0[0x2a0];
    UnkCollisionContainer* collision;
};

struct UnkHydrogigaAI2_A3_b64 {
    u8 pad_0x0[0x30];
    UnkHydrogigaOwner2_A3_b64* owner;
};

void fn_71005c05b0(UnkHydrogigaAI2_A3_b64* self, void* arg, UnkHydrogigaRequest_A3_b64* request) {
    fn_7101105c90(reinterpret_cast<UnkKraidAI2*>(self), arg, reinterpret_cast<UnkKraidRequest*>(request));
    UnkCollisionContainer* collision = self->owner->collision;
    CStrId name(collision ? *fn_7100864018(collision, request->source) : base::global::CStrId::Empty());
    CStrId id(request->source ? request->source->id : base::global::CStrId::Empty());
    const bool name_is_1 = name == g_unk_71726eb430[1];
    const bool id_is_4 = id == g_unk_71726eb430[4];
    const bool id_is_2 = id == g_unk_71726eb430[2];
    const bool id_is_3 = id == g_unk_71726eb430[3];
    const bool name_is_0 = name == g_unk_71726eb430[0];
    if (name_is_1 || id_is_4 || id_is_2 || id_is_3 || name_is_0)
        request->field_0xc8 = 1;
}
