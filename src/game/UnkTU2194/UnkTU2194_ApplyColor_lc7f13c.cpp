// Unit 2194: sampler handler that sends a clamped color to one material constant color slot of
// one model part, or of every part when no part is named.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/UnkTU218.h"
#include "game/UnkTU2185.h"
#include "types.h"

[[noreturn]] void fn_7100c7f3e0();

struct UnkColorSink_f13c {
    u8 pad_0x0[0x30];
    base::math::CVector4D* value;  // 0x30
};

struct UnkPart_f13c {
    u8 pad_0x0[0x14c];
    base::math::CVector4D geometryColors[10];  // 0x14c
    u8 pad_0x1ec[4];
    UnkColorSink_f13c* geometrySinks[10];      // 0x1f0
    base::math::CVector4D materialColors[10];  // 0x240
    UnkColorSink_f13c* materialSinks[10];      // 0x2e0
};
static_assert(__builtin_offsetof(UnkPart_f13c, geometrySinks) == 0x1f0, "layout");
static_assert(__builtin_offsetof(UnkPart_f13c, materialSinks) == 0x2e0, "layout");

struct UnkPartTable_f13c {
    u8 pad_0x0[0x2c];
    u32 count;                // 0x2c
    u8 pad_0x30[0x18];
    UnkPart_f13c** parts;     // 0x48
};

struct UnkModel_f13c {
    u8 pad_0x0[0x78];
    UnkPartTable_f13c* table;  // 0x78
};

struct UnkModelHolder_f13c {
    u8 pad_0x0[0x138];
    UnkModel_f13c* model;  // 0x138
};

struct UnkRender_f13c {
    u8 pad_0x0[0x50];
    UnkModelHolder_f13c* holder;  // 0x50
};

struct UnkOwner_f13c {
    u8 pad_0x0[0x228];
    UnkRender_f13c* render;  // 0x228
};

struct UnkColorKey_f13c {
    u64 part;       // 0x0
    u64 slot_hash;  // 0x8
    u64 kind_hash;  // 0x10
};

struct UnkColorParams_f13c {
    base::color::CColor4F* color;  // 0x0
    u8 pad_0x8[8];
    UnkColorKey_f13c* key;         // 0x10
    u8 pad_0x18[0x18];
    UnkOwner_f13c* owner;          // 0x30
    u32 failed;                    // 0x38
};

// Stores a color in one slot of a part and in the slot's sink, if it has one.
static inline void SetSlot(base::math::CVector4D* colors, UnkColorSink_f13c** sinks, u32 slot,
                           const base::math::UnkVector4D& v) {
    fn_710007b518(&colors[slot], &v);
    if (UnkColorSink_f13c* sink = sinks[slot])
        *sink->value = v;
}

// The sampled parameter block (src/game_aca57c/fn_7100c79a80.cpp's UnkSampleParams), seen through this
// handler's view.
struct UnkSampleParams;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100c7f13c(UnkSampleParams* p_) {
    UnkColorParams_f13c* params = reinterpret_cast<UnkColorParams_f13c*>(p_);
    if (params->failed)
        fn_7100c7f3e0();
    UnkRender_f13c* render = params->owner->render;
    if (!render)
        return;
    UnkModelHolder_f13c* holder = render->holder;
    if (!holder)
        return;

    const base::color::CColor4F* in = params->color;
    f32 r = in->r, g = in->g, b = in->b, a = in->a;
    base::color::CColor4F color;
    color.r = r <= 0.0f ? 0.0f : r;
    color.g = g <= 0.0f ? 0.0f : g;
    color.b = b <= 0.0f ? 0.0f : b;
    color.a = a <= 0.0f ? 0.0f : a;

    u32 slot = fn_7100c7b648(params->key->slot_hash);
    u64 h = params->key->kind_hash;
    u32 kind;
    if (h == 0xbd2673e0bce97b56ull)
        kind = 1;
    else if (h == 0x61839512038ac025ull)
        kind = 0;
    else
        kind = StringCrc64("E_GEOMETRY", 10) == h ? 2 : 0x7fffffff;

    if (params->key->part == (u64)-1) {
        for (u32 i = 0; i < holder->model->table->count; i++) {
            UnkPart_f13c* part = holder->model->table->parts[i];
            switch (kind) {
            case 0: {
                base::math::UnkVector4D v = fn_7100030878(&color);
                SetSlot(part->materialColors, part->materialSinks, slot, v);
                break;
            }
            case 1: {
                base::math::UnkVector4D v = fn_7100030878(&color);
                SetSlot(part->geometryColors, part->geometrySinks, slot, v);
                break;
            }
            }
        }
    } else {
        u32 id = (u32)-1;
        if (!fn_7100199d88(holder->model->table, &params->key->part, &id))
            return;
        UnkPart_f13c* part = holder->model->table->parts[id];
        switch (kind) {
        case 0: {
            base::math::UnkVector4D v = fn_7100030878(&color);
            SetSlot(part->materialColors, part->materialSinks, slot, v);
            break;
        }
        case 1: {
            base::math::UnkVector4D v = fn_7100030878(&color);
            SetSlot(part->geometryColors, part->geometrySinks, slot, v);
            break;
        }
        }
    }
}
