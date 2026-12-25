// CChozoWarriorGlaiveWalljumpAttack unit: the attack's event handler. When an action ends it picks the next
// one from the ended action's hash: the AI's own track, or a jump or a turn towards the other actor, chosen by
// its side, the way the warrior faces and its height.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_5821e4/CAttackDtor.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

__attribute__((visibility("hidden"))) extern const Vector3 g_unk_71016499a0;  // the way to the right
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_71016499ac;  // the way to the left
extern const u64 g_unk_71016499b8;                                            // reached through the GOT
extern const u64 g_unk_71016499c0;                                            // reached through the GOT
extern const u64 g_unk_71016499c8;                                            // reached through the GOT
extern const u64 g_unk_71016499d0;                                            // reached through the GOT

struct UnkGlaiveCharClass_l495a84 : ReflectedObject {
    u8 pad_0x8[0xec];
    f32 reach;  // 0xf4: half the width of the band the other actor must be in
};

struct UnkGlaiveAI_l495a84 : ReflectedObject {
    u8 pad_0x8[0x8];
    UnkGlaiveCharClass_l495a84* char_class;  // 0x10
};

struct UnkGlaiveAction_l495a84 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkGlaiveTrack_l495a84 {
    u8 pad_0x0[0x38];
    UnkGlaiveAction_l495a84* action;  // 0x38
};

struct UnkGlaiveSource_l495a84 {
    u8 pad_0x0[0x10];
    UnkGlaiveTrack_l495a84* track;  // 0x10
};

struct UnkGlaiveEvent_l495a84 {
    s32 kind;
    UnkGlaiveSource_l495a84* source;  // 0x8
};

struct UnkGlaiveAttack_l495a84 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

// The turn (vtable g_unk_7101a24b58) handed to the owner's navigation at +0x298.
struct UnkGlaiveTurnQuery_l495a84 {
    void** vtable;
    Vector3 way;  // 0x8
    bool has_way;  // 0x14
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    void Set(const Vector3& v) {
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        vtable = g_unk_7101a24b58 + 2;
        field_0x30 = 0;
        way = v;
        has_way = true;
    }
};
static_assert(sizeof(UnkGlaiveTurnQuery_l495a84) == 0x38, "layout");

// The attack's actions play on this track.
static const u64 kBodyTrack = 0xf4061ff25a2163d6;

bool fn_7100495a84(UnkGlaiveAttack_l495a84* self, const UnkGlaiveEvent_l495a84* event) {
    if (event->kind != 1)
        return true;
    switch (event->source->track->action->id) {
    case 0x318c3cc91bcee66full: {
        UnkGlaiveAI_l495a84* ai = static_cast<UnkGlaiveAI_l495a84*>(self->owner->field_0x240);
        if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100497f2c()))
            break;
        void* animation = self->owner->field_0x220;
        if (!animation)
            break;
        u64 action = fn_710049c59c(reinterpret_cast<UnkWarriorAI_l49c59c*>(ai)).data->Key();
        UnkSendAction(animation, action, kBodyTrack, 2, base::global::timeline::AllLayers().bits);
        break;
    }
    case 0xa7859e19ae4a200bull:
    case 0xe02fe4f005addf3full:
    case 0x5301a84e060a8050ull: {
        UnkActor* other = fn_7100d7c990(self->owner);
        UnkGlaiveAI_l495a84* ai = static_cast<UnkGlaiveAI_l495a84*>(self->owner->field_0x240);
        if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100497f2c()))
            break;
        UnkGlaiveCharClass_l495a84* char_class = ai->char_class;
        if (!char_class)
            break;
        bool typed = fn_710009d50c(char_class->refl_GetDynamicClass(), fn_7100496fbc());
        if (!other || !typed || !self->owner->field_0x220)
            break;
        const base::math::Matrix44& m =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        f32 fx = m.m[2];
        f32 fy = m.m[6];
        f32 fz = m.m[10];
        Vector3 way = other->field_0x44 > self->owner->field_0x44 ? g_unk_71016499a0 : g_unk_71016499ac;
        // Whether the other actor hangs above the warrior, within its reach.
        bool above = other->field_0x208 && fn_71009e8524(other->field_0x208) &&
                     other->field_0x44 >= self->owner->field_0x44 - char_class->reach &&
                     other->field_0x44 <= self->owner->field_0x44 + char_class->reach &&
                     other->field_0x54 >= self->owner->field_0x54 &&
                     other->field_0x54 <= self->owner->field_0x54 + 900.0f;
        const bool facing = fx * way.x + fy * way.y + fz * way.z > 0.0f;
        void* animation;
        u64 level, high;  // the action for each height
        u64 action;
        switch (static_cast<u32>(facing)) {
        case 1:
            // Declared ahead of later case labels (no lifetime markers): each request keeps its own slots.
            base::reflection::UnkReflTypeIdArg jump_mode, jump_layers;
            animation = self->owner->field_0x220;
            level = g_unk_71016499c0;
            high = g_unk_71016499b8;
            jump_mode.id = 0;
            action = above ? high : level;
            jump_layers.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, action, kBodyTrack, &jump_mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &jump_layers);
            break;
        case 0:
            if (void* navigation = self->owner->field_0x298) {
                UnkGlaiveTurnQuery_l495a84 query;
                query.Set(way);
                fn_71006f4b0c(navigation, &query, 0);
            }
            base::reflection::UnkReflTypeIdArg turn_mode, turn_layers;
            animation = self->owner->field_0x220;
            level = g_unk_71016499d0;
            high = g_unk_71016499c8;
            turn_mode.id = 0;
            action = above ? high : level;
            turn_layers.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, action, kBodyTrack, &turn_mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &turn_layers);
            break;
        default:
            break;
        }
        break;
    }
    }
    return true;
}
