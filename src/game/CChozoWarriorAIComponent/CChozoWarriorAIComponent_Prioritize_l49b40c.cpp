// CChozoWarriorAIComponent unit (tools/tu_map.py unit 733): fills the other object's attack list (+0x28) through the
// base handler, then reorders it: at times drops the attack at +0x14a78 when the owner faces the shorter end of its
// path, at times picks the one at +0x14ae0, and moves the picked attack (+0x14b30) to the front.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>
#include "base/UnkSList.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAIReach.h"
#include "game/UnkFanBombList_ovb0122.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkChozoWarriorTuning_l49b40c {
    u8 pad_0x0[0x2c];
    f32 drop_chance;  // 0x2c
};

extern UnkChozoWarriorTuning_l49b40c g_tunable_char_class_chozo_warrior_glaive_walljump_attack;

struct UnkFanBombs_l49b40c {
    u8 pad_0x0[0x8];
    u32 count;  // 0x8
};

u32 fn_7100ed7268(void* sounds);

struct UnkChozoWarriorListTag_l49b40c;
using UnkChozoWarriorList_l49b40c = base::UnkSList<UnkChozoWarriorListTag_l49b40c>;

struct UnkChozoWarriorActive_l49b40c {
    u8 pad_0x0[0x8];
    void* attack;  // 0x8
};

struct UnkChozoWarriorTarget_l49b40c {
    u8 pad_0x0[0x10];
    UnkChozoWarriorActive_l49b40c* active;  // 0x10
};

struct UnkChozoWarriorOther_l49b40c {
    u8 pad_0x0[0x20];
    UnkChozoWarriorTarget_l49b40c* target;  // 0x20
    UnkChozoWarriorList_l49b40c list;       // 0x28
};

struct UnkChozoWarriorOwner_l49b40c {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f8 - 0x78];
    void* tracked;  // 0x1f8
};

struct UnkChozoWarriorAI_l49b40c;

struct UnkChozoWarriorAIVtbl_l49b40c {
    u8 pad_0x0[0x3c8];
    f32 (*vf_0x3c8)(UnkChozoWarriorAI_l49b40c* self);
};

struct UnkChozoWarriorAttackBase_l49b40c {
    void** vtable;
};

struct UnkChozoWarriorAttack_l49b40c : UnkChozoWarriorAttackBase_l49b40c {
    u8 pad_0x8[0x48];
};

struct UnkChozoWarriorAI_l49b40c {
    UnkChozoWarriorAIVtbl_l49b40c* vtable;
    u8 pad_0x8[0x28];
    UnkChozoWarriorOwner_l49b40c* owner;  // 0x30
    u8 pad_0x38[0x1128 - 0x38];
    f32 field_0x1128;
    u8 pad_0x112c[0x14a78 - 0x112c];
    u8 attack_0x14a78[0x68];
    UnkChozoWarriorAttack_l49b40c attack_0x14ae0;
    UnkChozoWarriorAttackBase_l49b40c* picked;  // 0x14b30
};
static_assert(__builtin_offsetof(UnkChozoWarriorAI_l49b40c, picked) == 0x14b30, "layout");

static inline f32 Random01() {
    return (rand() & 0x7fff) * (1.0 / 32767.0);
}

static inline f32 RandomRange(f32 lo, f32 hi) {
    return Random01() * (hi - lo) + lo;
}

static inline s32 IndexOf(UnkChozoWarriorList_l49b40c* list, const u64& v) {
    u32 i = 0;
    for (UnkChozoWarriorList_l49b40c::Node* n = list->head; n; n = n->next, ++i)
        if (n->value == v)
            return static_cast<s32>(i);
    return -1;
}

static inline UnkChozoWarriorList_l49b40c::Node* Find(UnkChozoWarriorList_l49b40c* list, const u64& v) {
    for (UnkChozoWarriorList_l49b40c::Node* n = list->head; n; n = n->next)
        if (n->value == v)
            return n;
    return nullptr;
}

static inline void Erase(UnkChozoWarriorList_l49b40c* list, UnkChozoWarriorList_l49b40c::Node* pos) {
    UnkChozoWarriorList_l49b40c::Node* prev = nullptr;
    for (UnkChozoWarriorList_l49b40c::Node* it = list->head; it;) {
        UnkChozoWarriorList_l49b40c::Node* next = it->next;
        if (it == pos) {
            if (prev) {
                prev->next = next;
                if (list->tail == pos)
                    list->tail = prev;
            } else {
                list->head = next;
            }
            if (--list->count == 0) {
                list->head = nullptr;
                list->tail = nullptr;
            }
            list->allocator->Free(pos);
            return;
        }
        prev = it;
        it = next;
    }
}

static inline void Remove(UnkChozoWarriorList_l49b40c* list, const u64& v) {
    if (UnkChozoWarriorList_l49b40c::Node* n = Find(list, v))
        Erase(list, n);
}

// The two ends of the owner's path, each moved in by the component's margin less half the owner's width.
static inline f32 PathStart(UnkChozoWarriorAI_l49b40c* self) {
    f32 base;
    CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(self), &base);
    UnkAIReach reach = fn_7100977b90(self->owner->tracked);
    f32 offset = self->vtable->vf_0x3c8(self) - reach.radius * 0.5f;
    return base - offset;
}

static inline f32 PathEnd(UnkChozoWarriorAI_l49b40c* self) {
    f32 base;
    fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(self), &base);
    UnkAIReach reach = fn_7100977b90(self->owner->tracked);
    f32 offset = self->vtable->vf_0x3c8(self) - reach.radius * 0.5f;
    return base + offset;
}

// The attack the target object is running.
static inline void* RunningAttack(UnkChozoWarriorOther_l49b40c* other) {
    UnkChozoWarriorActive_l49b40c* active = other->target->active;
    return active ? active->attack : nullptr;
}

struct UnkChozoWarriorXAI_l48f748;
struct UnkChozoXOther_l48f748;

// The X warrior's component, which passes itself on to this one, declares the parameters.
void fn_710049b40c(UnkChozoWarriorXAI_l48f748* component, UnkChozoXOther_l48f748* selector, u32 id, bool flag) {
    auto* self = reinterpret_cast<UnkChozoWarriorAI_l49b40c*>(component);
    auto* other = reinterpret_cast<UnkChozoWarriorOther_l49b40c*>(selector);
    fn_710110bb4c(reinterpret_cast<UnkQuetzoaXAI_ovb0134*>(self), reinterpret_cast<UnkQuetzoaOther_ovb0134*>(other),
                  id, false);
    if (!self->picked) {
        u64 dropped = reinterpret_cast<u64>(self->attack_0x14a78);
        if (IndexOf(&other->list, dropped) >= 0) {
            f32 roll = Random01();
            if (g_tunable_char_class_chozo_warrior_glaive_walljump_attack.drop_chance > roll) {
                f32 x = self->owner->transform.m[3];
                f32 start = PathStart(self);
                f32 end = PathEnd(self);
                if ((fn_710002614c(&self->owner->transform).m[2] >= 0.0f && end - x < x - start) ||
                    (fn_710002614c(&self->owner->transform).m[2] < 0.0f && x - start < end - x))
                    Remove(&other->list, dropped);
            }
        }
        if ((self->field_0x1128 > -1.0f && self->field_0x1128 < 1.0f) || fn_7100ed7268(g_unk_71726af0b0) != 0 ||
            reinterpret_cast<UnkFanBombs_l49b40c*>(fn_7100aba0a8())->count != 0) {
            if (RunningAttack(other) != &self->attack_0x14ae0 &&
                IndexOf(&other->list, reinterpret_cast<u64>(&self->attack_0x14ae0)) >= 0 &&
                RandomRange(0.0f, 1.0f) > 0.5f)
                self->picked = &self->attack_0x14ae0;
        }
    }
    if (self->picked) {
        const u64& picked = reinterpret_cast<const u64&>(self->picked);
        if (IndexOf(&other->list, picked) >= 0) {
            Remove(&other->list, picked);
            other->list.PushFront(picked);
        }
        self->picked = nullptr;
    }
}
