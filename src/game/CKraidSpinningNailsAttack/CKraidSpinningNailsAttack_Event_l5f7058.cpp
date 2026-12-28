// CKraidSpinningNailsAttack's unit (tools/tu_map.py unit 918): on its event, takes the next nail entry and sends the
// owner's character class a track: relax when none is left or Kraid (phase 1) is high above its target, else the
// entry's track by kind and side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CKraidAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;

struct UnkKraidNailsAttack_A4_b71;
void CKraidSpinningNailsAttack_TakeNextPatternNailsDef(UnkKraidNailsAttack_A4_b71* self);

// The id table's slot this file reads (not yet a member of UnkGameManagerIdTable).
struct UnkIdTableSlot_l5f7058 {
    u8 pad_0x0[0x10c0];
    CStrId field_0x10c0;
};

struct UnkKraidAI_l5f7058 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1140 - 0x8];
    u32 phase;  // 0x1140
};

// The nail entry taken last: its track kind (1 to 4) and side.
struct UnkKraidNailEntry_l5f7058 {
    u8 pad_0x0[0x8];
    u32 kind;  // 0x8
    u32 side;  // 0xc
};

struct UnkKraidNailsAttack_l5f7058 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x48];
    UnkKraidNailEntry_l5f7058* entry;  // 0x58
};

struct UnkEventTarget_l5f7058 {
    u8 pad_0x0[0x38];
    CStrId track;  // 0x38
};

struct UnkEventSource_l5f7058 {
    u8 pad_0x0[0x10];
    UnkEventTarget_l5f7058* target;  // 0x10
};

struct UnkEvent_l5f7058 {
    u32 kind;
    UnkEventSource_l5f7058* source;  // 0x8
    CStrId id;                       // 0x10
};

// The tracks of each entry kind, by side (0, 2, other).
extern const u64 g_unk_710164a180;
extern const u64 g_unk_710164a188;
extern const u64 g_unk_710164a190;
extern const u64 g_unk_710164a198;
extern const u64 g_unk_710164a1a0;
extern const u64 g_unk_710164a1a8;
extern const u64 g_unk_710164a1b0;
extern const u64 g_unk_710164a1b8;
extern const u64 g_unk_710164a1c0;
extern const u64 g_unk_710164a1c8;
extern const u64 g_unk_710164a1d0;
extern const u64 g_unk_710164a1d8;

static const u64 kRelaxTrack = 0x8d46827d12e936a6ull;

static inline u64 BySide(u32 side, const u64& side0, const u64& side2, const u64& other) {
    return (side == 0 ? side0 : side == 2 ? side2 : other);
}

// Sends a track with mode 0 (as UnkSpitSend) through the caller's descriptors.
static inline void Send(void* animation, u64 hash, base::reflection::UnkReflTypeIdArg* mode,
                        base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, mode, &g_action_blend_time_default, &g_anim_time_ref_start, mask);
}

static inline bool IsHighAboveTarget(UnkKraidNailsAttack_l5f7058* self) {
    auto* ai = static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240);
    UnkKraidAI_l5f7058* kraid = static_cast<UnkKraidAI_l5f7058*>(
        fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005fac74()) ? ai : nullptr);
    return kraid->phase == 1 && fn_71005fd8c0(kraid).y > fn_7100d7c990(self->owner)->field_0x54 + 200.0f;
}

// CLEANUP(steering): a switch on the bool: the two sends' requests keep stack slots of their own, as the original
bool fn_71005f7058(UnkKraidNailsAttack_l5f7058* self, UnkEvent_l5f7058* event) {
    if (event->kind != 1)
        return true;
    UnkEventTarget_l5f7058* target = event->source->target;
    const UnkIdTableSlot_l5f7058& table = reinterpret_cast<const UnkIdTableSlot_l5f7058&>(GameManagerIdTable());
    const auto* handled = table.field_0x10c0.data;
    if (event->id.data->Key() != handled->Key())
        return true;
    if (target->track.data->Key() == kRelaxTrack)
        return true;

    CKraidSpinningNailsAttack_TakeNextPatternNailsDef(reinterpret_cast<UnkKraidNailsAttack_A4_b71*>(self));
    void* animation = self->owner->field_0x220;
    bool relax = !self->entry || IsHighAboveTarget(self);

    switch (static_cast<int>(relax)) {
    case 1:
        // Declared ahead of a later case label (no lifetime markers): both requests keep their own slots.
        base::reflection::UnkReflTypeIdArg relax_mode;
        base::reflection::UnkReflTypeIdArg relax_mask;
        base::reflection::UnkReflTypeIdArg mode;
        base::reflection::UnkReflTypeIdArg mask;
        Send(animation, kRelaxTrack, &relax_mode, &relax_mask);
        break;
    default:
        UnkKraidNailEntry_l5f7058* entry = self->entry;
        u64 hash;
        switch (entry->kind) {
        case 1:
            hash = BySide(entry->side, g_unk_710164a180, g_unk_710164a188, g_unk_710164a190);
            break;
        case 3:
            hash = BySide(entry->side, g_unk_710164a1b0, g_unk_710164a1b8, g_unk_710164a1c0);
            break;
        case 4:
            hash = BySide(entry->side, g_unk_710164a1c8, g_unk_710164a1d0, g_unk_710164a1d8);
            break;
        case 2:
            hash = BySide(entry->side, g_unk_710164a198, g_unk_710164a1a0, g_unk_710164a1a8);
            break;
        default:
            hash = static_cast<u64>(-1);
            break;
        }
        Send(animation, hash, &mode, &mask);
        break;
    }
    return true;
}
