// UnkTU2553 (the game manager): makes `actor` the player. The old player hands its components of the
// shared kinds over to the new one, and the new one is placed at `pos` (and turned to `dir`).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <initializer_list>

#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/ComponentKinds.h"
#include "game/UnkActor.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

namespace base {
struct IAllocator;
}
namespace base::math {
struct Vector3;
}

// The getter of the "DAMAGE" kind's id (0x71007af0f0), as src/reflection_statics/ writes it: one static, one symbol.
struct UnkRefl_fn_71007af0f0;
template <>
struct base::reflection::UnkReflStatic<UnkRefl_fn_71007af0f0> {
    static constexpr const char* name = "DAMAGE";
};
// The same for "SPECIALENERGY" (0x7100a1ff98).
struct UnkRefl_fn_7100a1ff98;
template <>
struct base::reflection::UnkReflStatic<UnkRefl_fn_7100a1ff98> {
    static constexpr const char* name = "SPECIALENERGY";
};

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x20];
alignas(8) char unk_statics_1[0x20];
alignas(8) char unk_statics_2[0x18];
alignas(8) char unk_statics_3[0x18];
alignas(8) char unk_statics_4[0x18];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0x88 bytes of statics between the list's guard and the list
void refl_UnkStaticsUse_7100df492c(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = &unk_statics_anchor;
}

struct UnkEntityComponents;
struct UnkActor_710023259c;
struct UnkStrIdArray {
    base::global::CStrId* data;
    u32 count;
};

void fn_7100d7b468(UnkEntityComponents* self, void* a);
void fn_7100d7b394(UnkEntityComponents* self, void* a);
void fn_7100d7822c(UnkActor_710023259c* from, UnkActor_710023259c* to, const UnkStrIdArray& names);
void fn_7100f0ccac(void* listeners, UnkWeakTarget* from, UnkWeakTarget* to);
void fn_7100f0cd54(void* listeners, UnkWeakTarget* to, UnkWeakTarget* from);

// A string-id vector built from a list of ids, a growth step, an allocator and allocation flags.
struct UnkKindList_df492c : UnkStrIdArray {
    u32 capacity;
    u32 step;
    bool growable;
    u32 flags;
    base::IAllocator* allocator;

    UnkKindList_df492c(std::initializer_list<CStrId> ids, u32 step, base::IAllocator* allocator,
                       u32 flags);  // fn_710097bb7c
    ~UnkKindList_df492c();          // fn_71008600a8
};

// The two kinds game/ComponentKinds.h does not have.
// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static inline const CStrId& Kind_DAMAGE() {
    return base::reflection::refl_GetStaticStrId<UnkRefl_fn_71007af0f0>();
}

static inline const CStrId& Kind_SPECIALENERGY() {
    return base::reflection::refl_GetStaticStrId<UnkRefl_fn_7100a1ff98>();
}

struct UnkPlayerOwner_df492c {
    u8 pad_0x0[0x38];
    u8 field_0x38[0x29b8 - 0x38];  // what is told when the player changes
    WeakHandle* player;            // 0x29b8
};

static inline UnkWeakTarget* Player(UnkPlayerOwner_df492c* self) {
    return self->player ? self->player->target : nullptr;
}

// vtable slot 0xd8: turns the actor (the callers pass true).
static inline void SetDirection(UnkActor* actor, const base::math::Vector3* dir) {
    reinterpret_cast<void (*)(UnkActor*, const base::math::Vector3*, bool)>(actor->vtable[0xd8 / 8])(actor, dir, true);
}

// CLEANUP(steering): padding: the unit's unwritten 0x88 bytes of statics between the list's guard and the list
void fn_7100df492c(void* manager, void* newPlayer, const void* pos, void* dir) {
    static const UnkKindList_df492c s_kinds(
        {Kind_DAMAGE(), Kind_INVENTORY(), Kind_INPUT(), Kind_FACTION(), Kind_LIFE(), Kind_SPECIALENERGY(),
         Kind_ABILITY(), Kind_MELEE(), Kind_AUDIO()},
        10, nullptr, 15);
    UnkPlayerOwner_df492c* self = static_cast<UnkPlayerOwner_df492c*>(manager);
    UnkWeakTarget* actor = static_cast<UnkWeakTarget*>(newPlayer);
    if (Player(self) == actor)
        return;

    UnkWeakTarget* old = Player(self);
    if (old) {
        fn_7100d7b468(reinterpret_cast<UnkEntityComponents*>(old), actor);
        fn_7100232864(reinterpret_cast<UnkEntityState*>(old), false);
        fn_7100f0ccac(self->field_0x38, old, actor);
    }
    AssignRef(&self->player, actor ? fn_7100d78378(actor) : nullptr);
    if (old)
        fn_7100d7822c(reinterpret_cast<UnkActor_710023259c*>(old), reinterpret_cast<UnkActor_710023259c*>(actor),
                      s_kinds);

    if (UnkActor* player = reinterpret_cast<UnkActor*>(Player(self))) {
        player->vf_0xd0(static_cast<const base::math::Vector3*>(pos), true);
        if (dir)
            SetDirection(reinterpret_cast<UnkActor*>(self->player->target), static_cast<const base::math::Vector3*>(dir));
        fn_7100232864(reinterpret_cast<UnkEntityState*>(Player(self)), true);
    }
    if (UnkWeakTarget* player = Player(self)) {
        fn_7100d7b394(reinterpret_cast<UnkEntityComponents*>(player), old);
        fn_7100f0cd54(self->field_0x38, actor, old);
    }
}
