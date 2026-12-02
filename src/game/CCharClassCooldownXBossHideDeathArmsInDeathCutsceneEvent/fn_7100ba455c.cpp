#include "game/CCharClassCooldownXBossHideDeathArmsInDeathCutsceneEvent.h"
#include "types.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CSpawnerActorBlueprint.h"

struct UnkEntity_b0165;

struct UnkPart_7100ba455c {
    u8 pad_0x0[0x30];
    u64 field_0x30; // 0x30
};

struct Unk7_7100ba455c {
    u8 pad_0x0[0x10];
    void* field_0x10; // 0x10
};

struct Unk2_7100ba455c {
    u8 pad_0x0[0x10];
    UnkPart_7100ba455c* field_0x10; // 0x10
    UnkPart_7100ba455c* field_0x18; // 0x18
    UnkPart_7100ba455c* field_0x20; // 0x20
    UnkPart_7100ba455c* field_0x28; // 0x28
    Unk7_7100ba455c* field_0x30; // 0x30
    bool field_0x38; // 0x38
    u8 pad_0x39[7];
};

struct UnkArms_7100ba455c {
    u8 pad_0x0[0x15658];
    Unk2_7100ba455c* field_0x15658; // 0x15658
    u8 pad_0x15660[8];
    u32 field_0x15668; // 0x15668
};

struct Unk4_7100ba455c {
    u8 pad_0x0[8];
    UnkEntity_b0165* field_0x8; // 0x8
    Unk4_7100ba455c* field_0x10; // 0x10
};

struct UnkMgr_7100ba455c {
    u8 pad_0x0[0x2638];
    Unk4_7100ba455c* field_0x2638; // 0x2638
};

struct UnkOwner_7100ba455c {
    u8 pad_0x0[0x228];
    UnkFlagTarget* field_0x228; // 0x228
};

struct UnkArgs_7100ba455c {
    UnkOwner_7100ba455c* field_0x0; // 0x0
};

static inline void sendPartId(UnkFlagTarget* target, const UnkPart_7100ba455c* part) {
    u64 id = part->field_0x30;
    fn_7101172780(target, reinterpret_cast<const char*>(&id));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100ba455c(void* self, UnkArgs_7100ba455c* args) {
    UnkFlagTarget* target = args->field_0x0->field_0x228;
    for (Unk4_7100ba455c* node = reinterpret_cast<UnkMgr_7100ba455c*>(g_unk_7101d47310)->field_0x2638; node;
         node = node->field_0x10) {
        UnkArms_7100ba455c* arms = static_cast<UnkArms_7100ba455c*>(fn_7100ba4680(node->field_0x8));
        if (!arms)
            continue;
        Unk2_7100ba455c* it = arms->field_0x15658;
        Unk2_7100ba455c* end = it + arms->field_0x15668;
        for (; it != end; ++it) {
            if ((!it->field_0x30 || !it->field_0x30->field_0x10) && !it->field_0x38) {
                sendPartId(target, it->field_0x18);
                sendPartId(target, it->field_0x20);
                sendPartId(target, it->field_0x28);
                sendPartId(target, it->field_0x10);
            }
        }
    }
}
