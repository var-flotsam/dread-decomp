// UnkTU811 (CEmmyAIComponent's unit): fn_7100554740 runs the base handler, registers the current scenario's
// "#<scenario>#<name>" key (and "#CentralUnit" on the E.M.M.I. scenario), sets the color and the animation, then
// reports the E.M.M.I. kind of the scenario to the settings board with the player's inventory.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkRecord_7101147868.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

extern CStrId g_unk_71726e2108 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20b0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20b8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20c0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20c8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20d0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20d8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20e0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20f0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e2100 __attribute__((visibility("hidden")));

void fn_7100ec78e8(u8* registry, const CStrId* key);
void fn_7101148b6c(void* inventory, CRntVector<UnkRecord_7101147868>* records);
void CInventoryComponent_AppendSamusInventoryRecord(void* inventory, CRntVector<UnkRecord_7101147868>* records);
void fn_7100ec4454(void* board, bool flag, CStrId a, CStrId b, CRntVector<UnkRecord_7101147868>* records);
void fn_71003af880(CRntVector<UnkRecord_7101147868>* self, UnkRecord_7101147868&& value);

struct UnkKindComponent_l554740 {
    virtual const base::reflection::CType* vf_0x0();
};

struct UnkOwner_l554740 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0x220 - 0x38];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkKindComponent_l554740* kind;  // 0x240
};

struct UnkEmmyAI_l554740 {
    u8 pad_0x0[0x30];
    UnkOwner_l554740* owner;  // 0x30
    u8 pad_0x38[0x2a020 - 0x38];
    base::math::CVector4D color;  // 0x2a020
    u8 pad_0x2a030[0x2a36c - 0x2a030];
    f32 field_0x2a36c;
};

struct UnkPlayer_l554740 {
    u8 pad_0x0[0x270];
    void* inventory;  // 0x270
};

// The settings board, built on first use.
struct UnkBoard_l554740 {
    u64 field_0x0;
    u64 field_0x8;
    union {
        u64 field_0x10;
        struct {
            u32 step;
            bool field_0x14;
        };
    };
    u64 field_0x18;
    base::IAllocator* allocator;  // 0x20
    union {
        u64 field_0x28;
        bool flag_0x28;
    };

    UnkBoard_l554740() : field_0x0(0), field_0x8(0), field_0x10(0), field_0x18(0xf), allocator(nullptr), field_0x28(0) {
        step = 10;
        field_0x14 = true;
        allocator = GetDefaultAllocator();
        flag_0x28 = true;
    }
};

static inline const CRntString* UseText(const CStrId& id) {
    ++id.data->reads;
    return &id.data->string;
}

// The scenario's slot in the report: the E.M.M.I. kind, or -1 for a scenario without one.
struct UnkKindSlot_l554740 {
    s64 packed;  // the kind in the high word
    static UnkKindSlot_l554740 Of(s32 kind) { return {static_cast<s64>(kind) << 32}; }
    s32 kind() const { return static_cast<s32>(packed >> 32); }
};

static inline UnkKindSlot_l554740 ScenarioKind(UnkEmmyAI_l554740* self, const CStrId& id) {
    if (id == g_unk_71726e20d0) {
        s32 kind = 0x17;
        if (UnkKindComponent_l554740* component = self->owner->kind) {
            if (fn_710009d50c(component->vf_0x0(), fn_71004fa488()))
                kind = 0x16;
        }
        return UnkKindSlot_l554740::Of(kind);
    }
    if (id == g_unk_71726e20d8)
        return UnkKindSlot_l554740::Of(0x18);
    if (id == g_unk_71726e20e0)
        return UnkKindSlot_l554740::Of(0x19);
    if (id == g_unk_71726e20f0)
        return UnkKindSlot_l554740::Of(0x1a);
    return UnkKindSlot_l554740::Of(id == g_unk_71726e2100 ? 0x1b : -1);
}

void fn_7100554740(UnkEmmyAI_l554740* self, void* arg) {
    fn_710110cca4(self, arg);
    const CStrId* scenario = fn_7100de9bf8(g_unk_7101d47310);
    u8* registry = g_unk_71726bc558;
    if (!registry) {
        registry = static_cast<u8*>(fn_71000839a0(0x10, 0x3f));
        fn_7100ec65fc(registry);
        g_unk_71726bc558 = registry;
    }
    {
        CRntString prefix = CRntString_ConcatCString(UseText(*scenario), "#");
        CRntString full = CRntString_Concat(&prefix, UseText(self->owner->name));
        CStrId key(full, true);
        fn_7100ec78e8(registry, &key);
    }
    if (scenario->data == g_unk_71726e2108.data) {
        registry = g_unk_71726bc558;
        if (!registry) {
            registry = static_cast<u8*>(fn_71000839a0(0x10, 0x3f));
            fn_7100ec65fc(registry);
            g_unk_71726bc558 = registry;
        }
        CRntString full = CRntString_ConcatCString(UseText(*scenario), "#CentralUnit");
        CStrId key(full, true);
        fn_7100ec78e8(registry, &key);
    }
    base::math::CVector4D color;
    color.x = 0.0f;
    color.y = 0.0f;
    color.z = 0.0f;
    color.w = 1.0f;
    fn_710007b518(&self->color, &color);
    self->field_0x2a36c = 0.15f;
    if (self->owner->animation)
        fn_710117ab64(self->owner->animation, true, &g_unk_71726e20b0);

    UnkPlayer_l554740* player = reinterpret_cast<UnkPlayer_l554740*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;
    void* inventory = player->inventory;
    {
        CStrId current = *fn_7100de9bf8(g_unk_7101d47310);
        if (ScenarioKind(self, current).kind() < 0)
            return;
    }
    CRntVector<UnkRecord_7101147868> records(0xf);
    CStrId name = g_unk_71726e20c8;
    CStrId current = *fn_7100de9bf8(g_unk_7101d47310);
    {
        UnkRecord_7101147868 record(name, static_cast<s64>(ScenarioKind(self, current).kind()));
        fn_71003af880(&records, static_cast<UnkRecord_7101147868&&>(record));
    }
    fn_7101148b6c(inventory, &records);
    CInventoryComponent_AppendSamusInventoryRecord(inventory, &records);
    UnkBoard_l554740* board = reinterpret_cast<UnkBoard_l554740*>(g_unk_71726bc568);
    if (!board) {
        board = new (fn_71000839a0(0x30, 0x3f)) UnkBoard_l554740;
        g_unk_71726bc568 = reinterpret_cast<UnkSettings_b0158*>(board);
    }
    fn_7100ec4454(board, true, g_unk_71726e20b8, g_unk_71726e20c0, &records);
    records.Free();
}
