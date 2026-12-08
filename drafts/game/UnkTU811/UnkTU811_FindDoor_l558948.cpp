// UnkTU811 (CEmmyAIComponent): looks through a list of nearby entities for a door shutter and, when one is
// found, records its position and whether the E.M.M.I. should react to it.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "types.h"

struct UnkEmmyAI_b0193;
bool fn_710054ead0(UnkEmmyAI_b0193*);

struct UnkDoorClass_l558948 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x90];
    base::global::CStrId name;  // 0x98
};
static_assert(__builtin_offsetof(UnkDoorClass_l558948, name) == 0x98, "UnkDoorClass_l558948 layout");

struct UnkDoorNode_l558948 {
    u8 pad_0x0[0x28];
    base::reflection::ReflectedObject* charClass;  // 0x28
    u8 pad_0x30[0x14];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkDoorEntity_l558948 {
    u8 pad_0x0[0x10];
    UnkDoorNode_l558948* node;  // 0x10
};

struct UnkDoorEntry_l558948 {
    UnkDoorEntity_l558948* entity;
    u8 pad_0x8[0x10];
};

struct UnkDoorList_l558948 {
    u8 pad_0x0[0x18];
    u8 timer[0x10C];                       // 0x18
    u32 count;                             // 0x124
    u8 pad_0x128[0x8];
    UnkDoorEntry_l558948 entries[1];       // 0x130

    UnkDoorEntry_l558948* begin() { return entries; }
    UnkDoorEntry_l558948* end() { return &entries[count]; }
};
static_assert(__builtin_offsetof(UnkDoorList_l558948, count) == 0x124, "UnkDoorList_l558948 layout");
static_assert(__builtin_offsetof(UnkDoorList_l558948, entries) == 0x130, "UnkDoorList_l558948 layout");

struct UnkEmmyOwner_l558948 {
    u8 pad_0x0[0x218];
    void* movement;                        // 0x218
    UnkAnimationComponent* animation;      // 0x220
};

struct UnkVec3_l558948 {
    f32 x, y, z;
};

struct UnkEmmyAI_l558948 {
    u8 pad_0x0[0x30];
    UnkEmmyOwner_l558948* owner;           // 0x30
    u8 pad_0x38[0x29418 - 0x38];
    u8 cooldown[0x29f26 - 0x29418];        // 0x29418
    u8 busy;                               // 0x29f26
    u8 pad_0x29f27[0x2a258 - 0x29f27];
    bool doorReaction;                     // 0x2a258
    u8 pad_0x2a259[3];
    UnkVec3_l558948 doorPos;               // 0x2a25c
};
static_assert(__builtin_offsetof(UnkEmmyAI_l558948, busy) == 0x29f26, "UnkEmmyAI_l558948 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l558948, doorReaction) == 0x2a258, "UnkEmmyAI_l558948 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l558948, doorPos) == 0x2a25c, "UnkEmmyAI_l558948 layout");

static inline bool IsCharClass(base::reflection::ReflectedObject* obj) {
    return fn_710009d50c(obj->refl_GetDynamicClass(), fn_71011abbd4());
}

static inline UnkDoorClass_l558948* AsCharClass(base::reflection::ReflectedObject* obj) {
    return static_cast<UnkDoorClass_l558948*>(IsCharClass(obj) ? obj : nullptr);
}

bool fn_7100558948(UnkEmmyAI_l558948* self, UnkDoorList_l558948* list) {
    fn_7100544fb8(reinterpret_cast<UnkEmmyAI_l544fb8*>(self), false);
    if (self->doorReaction)
        return false;
    if (fn_710117ae38(self->owner->animation, 0x785e4fb1e8de46cbULL, false))
        return false;
    if (fn_710117ae38(self->owner->animation, 0x30d9709f9a2a7864ULL, false))
        return false;
    if (fn_710117ae38(self->owner->animation, 0x76244453272b959aULL, false))
        return false;
    if (!fn_710002fb70(list->timer))
        return false;
    if (fn_710002fb70(self->cooldown))
        return false;
    if (self->busy)
        return false;

    static base::global::CStrId s_doorShutter("doorshutter", true);
    for (UnkDoorEntry_l558948& entry : *list) {
        if (!entry.entity || !entry.entity->node)
            continue;
        base::reflection::ReflectedObject* obj = entry.entity->node->charClass;
        if (!obj || !IsCharClass(obj))
            continue;
        if (!(AsCharClass(entry.entity->node->charClass)->name == s_doorShutter))
            continue;

        UnkDoorNode_l558948* node = entry.entity->node;
        UnkVec3_l558948 pos = {node->x, node->y, node->z};
        self->doorPos = pos;
        if (self->owner->movement) {
            if (fn_71010cc3a4(self->owner->movement) == 1)
                self->doorReaction = !fn_710054ead0(reinterpret_cast<UnkEmmyAI_b0193*>(self));
            else if (fn_71010cc3a4(self->owner->movement) == 4)
                self->doorReaction = true;
        }
        return false;
    }
    return false;
}
