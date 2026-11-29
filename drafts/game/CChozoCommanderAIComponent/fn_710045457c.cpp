#include "types.h"
#include "base/UnkNamedRegistry.h"
#include "base/core/AssetName.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "base/UnkPooledStrId.h"
#include "game/UnkGameManager.h"

// An object that holds a string at +0x10 and counts its reads at +0x44.
struct Unk1_710045457c {
    u8 pad_0x0[0x10];
    base::global::CRntString field_0x10;  // 0x10
    u8 pad_0x40[0x4];
    s32 field_0x44;  // 0x44

    // The string, counting the read.
    const base::global::CRntString& Text() {
        ++field_0x44;
        return field_0x10;
    }
};

extern Unk1_710045457c* g_unk_71726c9528[3] __attribute__((visibility("hidden")));

struct UnkChozoCommanderAI_710045457c {
    u8 pad_0x0[0x30];
    void* field_0x30;  // 0x30
};

void fn_710045457c(UnkChozoCommanderAI_710045457c* self) {
    fn_7100d7b054(self->field_0x30, 0.1f);
    fn_7100df28d0(g_unk_7101d47310, g_unk_71726c9528[0]->Text(), g_unk_71726c9528[1]->Text(), g_unk_71726c9528[2]->Text(),
                  base::global::CStrId(g_unk_710162e2ed, true), 1, base::global::CRntString(g_unk_710162e2ed),
                  base::global::CStrId::Empty(), 0, nullptr, 0.0f);
}
