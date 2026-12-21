// CShelmitAIComponent's unit (tools/tu_map.py unit 1054): ends or starts the grab mode (+0x14780). With the first
// flag it enters mode 1 (fn_71006bc004 unless told to skip, the two model flags, the navigation's and the
// owner's effect blocks, fn_71006ba61c); without it, unless told to skip, it sends the owner's character
// class the action picked by the number its property bag holds, then tells the held target's +0x208 object to
// stop. Either way the mode's timer and target handle are dropped. Names and layouts are placeholders.
#include <algorithm>

#include "../../../src/game_s2/UnkSpitSend.h"
#include "../../../src/game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "game/CEnemyMovement.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CShelmitAIComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkAIComponent.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU56.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a2e208[];

// The property id the number is read under.
__attribute__((visibility("hidden"))) extern CStrId g_unk_71727071a0;
// The two actions the number picks between.
__attribute__((visibility("hidden"))) extern u64 g_unk_71016478e0;
__attribute__((visibility("hidden"))) extern u64 g_unk_7101647908;

struct UnkShelmitAI_b56a3;
void fn_71006bc004(UnkShelmitAI_b56a3* self);
void fn_71006ba61c(void* self);

struct UnkShelmitCharClass_l6baa5c {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkShelmitTarget_l6baa5c {
    u8 pad_0x0[0x208];
    void* field_0x208;
};

// What the owner's +0x218 object keeps at +0x70: three words the kind-5 block copies.
struct UnkShelmitSink_l6baa5c {
    u8 pad_0x0[0x70];
    u32 field_0x70;
    u32 field_0x74;
    u32 field_0x78;
};

// The kind-5 block (game_s2/UnkParams.h) with its first 12 bytes as words.
struct UnkParams5_l6baa5c {
    void** vtable;
    u32 field_0x8[3];
    u8 field_0x14;
    u8 pad_0x15[3];
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u8 field_0x20[16];
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

// The kind-3 effect block (game/UnkEffectParams_b0117.h) as far as it is set here.
struct UnkEffectParams_l6baa5c {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    u8 field_0x18[13];
    u8 pad_0x25[3];
    u8 field_0x28[13];
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkShelmitBlock_l6baa5c {
    s32 mode;
    u8 pad_0x4[0x4];
    WeakHandle* handle;
    u32 field_0x10;
};

struct UnkShelmitAI_l6baa5c : UnkAIComponent {
    u8 pad_0x146b0[0x14780 - 0x146b0];
    UnkShelmitBlock_l6baa5c block;  // 0x14780
};

static inline PropertyRecord* FindRecord_l6baa5c(PropertyBag& bag, u64 key) {
    PropertyRecord* records = bag.records.data;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

// Reads the number stored under `key` (a float, or an integer made a float) into `out`.
static inline void ReadNumber_l6baa5c(PropertyBag& bag, const CStrId& key, f32* out) {
    PropertyRecord* it = FindRecord_l6baa5c(bag, key.data->Key());
    if (it == &bag.records.data[bag.records.count])
        return;
    switch (it->kind) {
    case 'f':
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, out, 4);
        break;
    case 'i': {
        s32 value;
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, &value, 4);
        *out = value;
        break;
    }
    }
}

static inline void SendMode_l6baa5c(void* target, u64 hash, u32 m) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = m;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}

void fn_71006baa5c(UnkShelmitAI_b49a3* ai, u32 enter, u32 skip) {
    UnkShelmitAI_l6baa5c* self = reinterpret_cast<UnkShelmitAI_l6baa5c*>(ai);
    UnkShelmitBlock_l6baa5c* block = &self->block;
    auto* charclass = static_cast<UnkShelmitCharClass_l6baa5c*>(self->field_0x30->field_0x220);
    if (charclass) {
        if (enter & 1) {
            if (!(skip & 1))
                fn_71006bc004(reinterpret_cast<UnkShelmitAI_b56a3*>(self));
            block->mode = 1;
            if (self->field_0x30 && self->field_0x30->field_0x228) {
                fn_7101172764(static_cast<UnkFlagTarget*>(self->field_0x30->field_0x228), g_unk_710164a738);
                fn_7101172780(static_cast<UnkFlagTarget*>(self->field_0x30->field_0x228), g_unk_710164a730);
            }
            UnkNavigation* navigation = fn_71010fccf8(self);
            if (self->field_0x30 && navigation) {
                if (auto* sink = static_cast<UnkShelmitSink_l6baa5c*>(self->field_0x30->field_0x218)) {
                    UnkParams5_l6baa5c params;
                    params.field_0x30 = 0;
                    __builtin_memset(params.field_0x20, 0, 16);
                    params.vtable = g_unk_7101a25b10 + 2;
                    params.field_0x34 = 5;
                    params.field_0x3d = 1;
                    params.field_0x39 = 0;
                    params.field_0x3b = 0;
                    params.field_0x18 = 0;
                    params.field_0x1c = 1;
                    params.field_0x8[0] = sink->field_0x70;
                    params.field_0x8[1] = sink->field_0x74;
                    params.field_0x8[2] = sink->field_0x78;
                    params.field_0x14 = 1;
                    fn_71006f4b0c(navigation, &params, 1);

                    UnkEffectParams_l6baa5c effect;
                    effect.field_0xc = 0;
                    effect.field_0x14 = 0;
                    __builtin_memset(effect.field_0x18, 0, 13);
                    __builtin_memset(effect.field_0x28, 0, 13);
                    effect.vtable = g_unk_7101a2e208 + 2;
                    effect.field_0x3d = 0;
                    effect.field_0x38 = 3;
                    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(sink), &effect, 1);
                    fn_71006ba61c(self);
                }
            }
        } else {
            if (!(skip & 1)) {
                f32 angle = 0.0f;
                ReadNumber_l6baa5c(charclass->bag, g_unk_71727071a0, &angle);
                const u64* action = angle > 0.0f ? &g_unk_71016478e0 : &g_unk_7101647908;
                SendMode_l6baa5c(charclass, *action, 1);
            }
            if (WeakHandle* handle = block->handle) {
                if (auto* target = reinterpret_cast<UnkShelmitTarget_l6baa5c*>(handle->target)) {
                    if (target->field_0x208)
                        fn_71009e85f4(target->field_0x208, true);
                }
            }
        }
    }
    block->field_0x10 = 0;
    ResetRef(&block->handle);
}
