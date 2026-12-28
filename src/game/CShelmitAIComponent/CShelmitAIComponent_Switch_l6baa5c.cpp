// CShelmitAIComponent's unit (tools/tu_map.py unit 1054): starts (first flag) or ends the mode kept at +0x14780,
// then drops the mode's timer and target handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CShelmitAIComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU56.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

// The property id the number is read under.
__attribute__((visibility("hidden"))) extern CStrId g_unk_71727071a0;
// The two actions the number picks between.
__attribute__((visibility("hidden"))) extern u64 g_unk_71016478e0;
__attribute__((visibility("hidden"))) extern u64 g_unk_7101647908;

struct UnkShelmitAI_b56a3;
void fn_71006bc004(UnkShelmitAI_b56a3* self);
void fn_71006ba61c(void* self);

struct UnkShelmitAnimation_l6baa5c {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkShelmitTarget_l6baa5c {
    u8 pad_0x0[0x208];
    void* field_0x208;
};

// What the owner's +0x218 object keeps at +0x70: a vector the kind-5 block copies.
struct UnkShelmitSink_l6baa5c {
    u8 pad_0x0[0x70];
    u32 field_0x70[3];
};

// A flag that may be left out of a block.
struct UnkShelmitOptBool_l6baa5c {
    bool value;
    bool has;
};

inline UnkShelmitOptBool_l6baa5c MakeOptBool_l6baa5c(bool value) {
    UnkShelmitOptBool_l6baa5c option;
    option.value = value;
    option.has = true;
    return option;
}

// The kind-5 block (game_s2/UnkParams.h) with its optional vector as words.
struct UnkShelmitParams5_l6baa5c {
    void** vtable;
    u32 field_0x8[3];
    u8 field_0x14;
    u8 pad_0x15[3];
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    UnkShelmitOptBool_l6baa5c field_0x38;
    UnkShelmitOptBool_l6baa5c field_0x3a;
    UnkShelmitOptBool_l6baa5c field_0x3c;
};

// An optional vector.
struct UnkShelmitOptVector_l6baa5c {
    f32 x, y, z;
    bool has;
};

// The kind-3 block handed to the owner's +0x218 (fn_71010c7e6c).
struct UnkShelmitParams3_l6baa5c {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    UnkShelmitOptVector_l6baa5c field_0x18;
    UnkShelmitOptVector_l6baa5c field_0x28;
    u32 field_0x38;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkShelmitMode_l6baa5c {
    s32 mode;
    u8 pad_0x4[0x4];
    WeakHandle* handle;
    u32 timer;

    void Clear() {
        timer = 0;
        ResetRef(&handle);
    }
};

struct UnkShelmitAI_b49a3 : UnkAIComponent {
    u8 pad_0x146b0[0x14780 - 0x146b0];
    u8 mode[sizeof(UnkShelmitMode_l6baa5c)];  // 0x14780, an UnkShelmitMode_l6baa5c
};
static_assert(__builtin_offsetof(UnkShelmitAI_b49a3, mode) == 0x14780, "layout");

// The record of the value whose name hashes to `key`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l6baa5c(PropertyBag& bag, u64 key) {
    PropertyRecord* records = bag.records.data;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

// Reads the number stored under `key` (a float, or an integer made a float) into `out`; leaves `out` as it
// is when the bag holds no number under it.
inline void ReadNumber_l6baa5c(PropertyBag& bag, const CStrId& key, f32* out) {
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

void fn_71006baa5c(UnkShelmitAI_b49a3* self, bool enter, bool skip) {
    UnkShelmitMode_l6baa5c* mode = reinterpret_cast<UnkShelmitMode_l6baa5c*>(self->mode);
    if (auto* animation = static_cast<UnkShelmitAnimation_l6baa5c*>(self->field_0x30->field_0x220)) {
        if (enter) {
            if (!skip)
                fn_71006bc004(reinterpret_cast<UnkShelmitAI_b56a3*>(self));
            mode->mode = 1;
            if (self->field_0x30 && self->field_0x30->field_0x228) {
                fn_7101172764(static_cast<UnkFlagTarget*>(self->field_0x30->field_0x228), g_unk_710164a738);
                fn_7101172780(static_cast<UnkFlagTarget*>(self->field_0x30->field_0x228), g_unk_710164a730);
            }
            UnkNavigation* navigation = fn_71010fccf8(self);
            UnkActor* owner = self->field_0x30;
            auto* sink = owner ? static_cast<UnkShelmitSink_l6baa5c*>(owner->field_0x218) : nullptr;
            if (navigation && sink) {
                UnkShelmitParams5_l6baa5c params;
                params.field_0x30 = 0;
                params.field_0x20 = 0;
                params.field_0x28 = 0;
                params.vtable = g_unk_7101a25b10 + 2;
                params.field_0x34 = 5;
                params.field_0x3c = MakeOptBool_l6baa5c(false);
                params.field_0x38.has = false;
                params.field_0x3a.has = false;
                params.field_0x18 = 0;
                params.field_0x1c = 1;
                params.field_0x8[0] = sink->field_0x70[0];
                params.field_0x8[1] = sink->field_0x70[1];
                params.field_0x8[2] = sink->field_0x70[2];
                params.field_0x14 = 1;
                fn_71006f4b0c(navigation, &params, 1);

                UnkShelmitParams3_l6baa5c effect;
                effect.field_0xc = 0;
                effect.field_0x14 = 0;
                effect.field_0x18 = {};
                effect.field_0x28 = {};
                effect.vtable = g_unk_7101a2e208 + 2;
                effect.field_0x3d = 0;
                effect.field_0x38 = 3;
                fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(sink), &effect, 1);
                fn_71006ba61c(self);
            }
        } else {
            if (!skip) {
                f32 number = 0.0f;
                ReadNumber_l6baa5c(animation->bag, g_unk_71727071a0, &number);
                const bool negative = number <= 0.0f;
                const u64 positive_action = g_unk_71016478e0;
                const u64 negative_action = g_unk_7101647908;
                const u64 action = negative ? negative_action : positive_action;
                UnkSendAction(animation, action, 0xf4061ff25a2163d6, 1, base::global::timeline::AllLayers().bits);
            }
            if (WeakHandle* handle = mode->handle) {
                if (auto* target = reinterpret_cast<UnkShelmitTarget_l6baa5c*>(handle->target)) {
                    if (target->field_0x208)
                        fn_71009e85f4(target->field_0x208, true);
                }
            }
        }
    }
    mode->Clear();
}
