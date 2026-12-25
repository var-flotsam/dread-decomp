// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU2566.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "base/UnkPooledStrId.h"
#include "base/reflection/CClass.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "base/snd/SoundHandle.h"

struct UnkGuiObject_b455b8 {
    virtual void vf_0x0(); virtual void vf_0x8(); virtual void vf_0x10(); virtual void vf_0x18();
    virtual void vf_0x20(); virtual void vf_0x28(); virtual void vf_0x30(); virtual void vf_0x38();
    virtual void vf_0x40(); virtual void vf_0x48(); virtual void vf_0x50(); virtual void vf_0x58();
    virtual void vf_0x60(); virtual void vf_0x68(); virtual void vf_0x70(); virtual void vf_0x78();
    virtual void vf_0x80(); virtual void vf_0x88(); virtual void vf_0x90(); virtual void vf_0x98();
    virtual void vf_0xa0(); virtual void vf_0xa8(); virtual void vf_0xb0(); virtual void vf_0xb8();
    virtual void vf_0xc0(); virtual void vf_0xc8(); virtual void vf_0xd0(); virtual void vf_0xd8();
    virtual void vf_0xe0(); virtual void vf_0xe8(); virtual void vf_0xf0(); virtual void vf_0xf8();
    virtual void vf_0x100(); virtual void vf_0x108(); virtual void vf_0x110(); virtual void vf_0x118();
    virtual void vf_0x120(); virtual void vf_0x128(); virtual void vf_0x130(); virtual void vf_0x138();
    virtual void vf_0x140(); virtual void vf_0x148(); virtual void vf_0x150(); virtual void vf_0x158();
    virtual void vf_0x160(); virtual void vf_0x168(); virtual void vf_0x170(); virtual void vf_0x178();
    virtual void vf_0x180(); virtual void vf_0x188(); virtual void vf_0x190(); virtual void vf_0x198();
    virtual void vf_0x1a0(); virtual void vf_0x1a8(); virtual void vf_0x1b0(); virtual void vf_0x1b8();
    virtual void vf_0x1c0(); virtual void vf_0x1c8(); virtual void vf_0x1d0(); virtual void vf_0x1d8();
    virtual void vf_0x1e0();
    virtual void vf_0x1e8(const char* name, bool arg);
};

struct Unk2_7100b455b8 {
    u8 pad_0x0[0x10];
    UnkGuiObject_b455b8* field_0x10;  // 0x10
};

struct UnkMapMenuEntry_b455b8 {
    u8 pad_0x0[0x10];
    s32 field_0x10;  // 0x10
};

struct Unk4_7100b455b8 {
    u8 pad_0x0[0x230];
    bool field_0x230;  // 0x230
    u8 pad_0x231[0x15f];
    Unk2_7100b455b8* field_0x390;  // 0x390
    u8 pad_0x398[0x550];
    bool field_0x8e8;  // 0x8e8
    u8 pad_0x8e9[0x3f];
    UnkMapMenuEntry_b455b8* field_0x928;  // 0x928
};

// Where the game manager's blackboard starts.
struct UnkBlackboardStart_b455b8 {
    u8 pad_0x0[0xe8];
};

struct Unk1_7100b455b8 {
    u8 pad_0x0[0x968];
    UnkBlackboardStart_b455b8 field_0x968;  // 0x968
    bool field_0xa50;  // 0xa50
};

static inline void PlayToggleSound_b455b8(Unk4_7100b455b8* self) {
    fn_7100fc9d78(g_unk_717275c380, self->field_0x8e8 ? &g_unk_71729f0178 : &g_unk_71729f0180,
                  self->field_0x390 ? self->field_0x390->field_0x10 : nullptr);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100b455b8(Unk4_7100b455b8* self) {
    if (self->field_0x230)
        return;
    self->field_0x8e8 = !self->field_0x8e8;

    Unk1_7100b455b8* manager = reinterpret_cast<Unk1_7100b455b8*>(g_unk_7101d47310);
    CGameBBPropID* id = reinterpret_cast<CGameBBPropID*>(g_unk_71727639d0.field_0x10);
    CBlackboard* blackboard = reinterpret_cast<CBlackboard*>(&manager->field_0x968);
    if (id->id.data == &g_string_pool->empty)
        fn_7100ae9a10(id, reinterpret_cast<GameBBPropDef*>(&g_unk_71727639d0), g_empty_str_id);
    CBlackboard::CSection* section = fn_71010472e0(blackboard, g_unk_71727cc990);
    if (section && !manager->field_0xa50) {
        bool* flag = &self->field_0x8e8;
        UnkTypedValue value = {base::reflection::ValueType<bool>(), flag};
        fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(id), &value);
    }

    if (!self->field_0x928)
        return;
    switch (self->field_0x928->field_0x10) {
    case 1:
        self->field_0x390->field_0x10->vf_0x1e8(self->field_0x8e8 ? "OpenMenuArea" : "CloseMenuArea", false);
        PlayToggleSound_b455b8(self);
        break;
    case 2:
        self->field_0x390->field_0x10->vf_0x1e8(self->field_0x8e8 ? "OpenMenuGlobal" : "CloseMenuGlobal", false);
        PlayToggleSound_b455b8(self);
        break;
    default:
        break;
    }
}
