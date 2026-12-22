// Unit 1444 of tools/tu_map.py: plays the owner's animation action that a string id names: tells the AI
// first (keeping its answer in the stored object), then picks the action's variant by `flag` and the unit's
// flags. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU376.h"
#include "types.h"

using base::global::CStrId;

bool fn_7101177258(UnkAnimationComponent* self, void* id, u64 variant, u64 key, const u32& flags, const ActionBlendTime& time,
                   const AnimTimeRef& start, const u32& c);

struct UnkAI_l972fd8 {
    void** vtable;

    void Ask(UnkObject_0x100* out, const CStrId* name) {
        reinterpret_cast<void (*)(UnkAI_l972fd8*, UnkObject_0x100*, const CStrId*)>(vtable[0x5a0 / 8])(this, out,
                                                                                                    name);
    }
};

// The stored object's working copy (fn_71002b57bc builds it, fn_71002b6094 destroys it).
struct UnkPayload_l972fd8 {
    alignas(8) u8 raw[0x100];

    UnkPayload_l972fd8() { fn_71002b57bc(Object()); }
    ~UnkPayload_l972fd8() { fn_71002b6094(Object()); }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
};

struct UnkVariant_l972fd8 {
    u8 raw[0x120];
};

// An action's variants, found by key.
struct UnkAction_l972fd8 {
    u8 pad_0x0[0x80];
    UnkVariant_l972fd8* variants;  // 0x80
    u64* keys;                     // 0x88
    u32 count;                     // 0x90

    UnkVariant_l972fd8* End() { return &variants[count]; }
    UnkVariant_l972fd8* Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &variants[i];
        return End();
    }
    UnkVariant_l972fd8* Get(u64 key) {
        UnkVariant_l972fd8* it = Find(key);
        return it == End() ? nullptr : it;
    }
};

struct UnkOwner_l972fd8 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkAI_l972fd8* ai;  // 0x240
};

struct UnkUnit1444_l972fd8 {
    u8 pad_0x0[0x30];
    UnkOwner_l972fd8* owner;  // 0x30
    u8 pad_0x38[0xd0 - 0x38];
    UnkObject_0x100 stored;  // 0xd0
    bool has_stored;         // 0x1d0
    u8 field_0x1d1;
    bool field_0x1d2;
    u8 pad_0x1d3[0x1ff - 0x1d3];
    bool field_0x1ff;
};
static_assert(__builtin_offsetof(UnkUnit1444_l972fd8, field_0x1ff) == 0x1ff, "layout");

// Sends the variant `variant` of the action `id` to the track `track`.
static inline bool SendVariant(UnkAnimationComponent* animation, u64 id, u64 variant, u64 track,
                               UnkFlags_7101176ea8 flags, const ActionBlendTime& blend, const AnimTimeRef& start,
                               UnkFlags_7101176ea8 layers) {
    return fn_7101177258(animation, reinterpret_cast<void*>(id), variant, track, flags.value, blend, start,
                         layers.value);
}

static const u64 kTrack_l972fd8 = 0xf4061ff25a2163d6;

// CLEANUP(steering): barrier: keeps the mode as two branches instead of a select
bool fn_7100972fd8(UnkUnit1444_l972fd8* self, const CStrId& name, bool flag) {
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return false;
    if (name.data == &g_string_pool->empty)
        return false;
    CStrId id(name);
    if (UnkAI_l972fd8* ai = self->owner->ai) {
        UnkPayload_l972fd8 answer;
        if (self->has_stored)
            fn_71002b5c90(answer.Object(), &self->stored);
        ai->Ask(answer.Object(), &id);
        fn_71002b5c90(&self->stored, answer.Object());
        self->has_stored = true;
    }
    u32 mode;
    if (fn_71011782ec(animation, kTrack_l972fd8) || fn_710117ae38(animation, id.data->Key(), false)) {
        mode = 10;
    } else {
        mode = 8;
        // Keeps the two modes on their own branches (no select).
        asm("" : "+r"(mode));
    }
    u8 alternate = self->field_0x1d2 ? self->field_0x1d1 : 0;
    UnkAction_l972fd8* action = static_cast<UnkAction_l972fd8*>(fn_7101176d34(
        reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation), reinterpret_cast<void*>(id.data->Key())));
    UnkVariant_l972fd8* first = nullptr;
    UnkVariant_l972fd8* second = nullptr;
    UnkVariant_l972fd8* third = nullptr;
    if (action) {
        first = action->Get(0x4f403ef0516a1314);
        second = action->Get(0x812f56e120664fcf);
        third = action->Get(0xf3f8923042110a1e);
    }
    if (flag) {
        if (alternate && first) {
            bool played = SendVariant(animation, id.data->Key(), 0x4f403ef0516a1314, kTrack_l972fd8, mode,
                                      g_action_blend_time_zero, g_anim_time_ref_start,
                                      base::global::timeline::AllLayers().bits);
            self->field_0x1ff = played;
            return played;
        }
        if (second)
            return SendVariant(animation, id.data->Key(), 0x812f56e120664fcf, kTrack_l972fd8, mode,
                               g_action_blend_time_zero, g_anim_time_ref_start,
                               base::global::timeline::AllLayers().bits);
    }
    if (alternate && third) {
        bool played = SendVariant(animation, id.data->Key(), 0xf3f8923042110a1e, kTrack_l972fd8, mode,
                                  g_action_blend_time_default, g_anim_time_ref_start,
                                  base::global::timeline::AllLayers().bits);
        self->field_0x1ff = played;
        return played;
    }
    return UnkSendAction(animation, id.data->Key(), kTrack_l972fd8, mode, base::global::timeline::AllLayers().bits);
}
