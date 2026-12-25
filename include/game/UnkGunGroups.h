#pragma once

// The two grouped gun lists of a gun component, and the search for a gun of one class by its id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

struct UnkGroupedGun : base::reflection::ReflectedObject {
    u8 pad_0x8[0x18];
    base::global::CStrId id;  // 0x20
};
static_assert(__builtin_offsetof(UnkGroupedGun, id) == 0x20, "layout");

using UnkGunGroup = base::global::CRntVector<UnkGroupedGun*>;
using UnkGunGroups = base::global::CRntVector<UnkGunGroup>;

struct UnkGunGroupsOwner {
    u8 pad_0x0[0xc8];
    UnkGunGroups primary;    // 0xc8
    UnkGunGroups secondary;  // 0xf0
};
static_assert(__builtin_offsetof(UnkGunGroupsOwner, secondary) == 0xf0, "layout");

// The gun if it is of the getter's class, else null.
template <const base::reflection::CClass* (*Getter)()>
static inline UnkGroupedGun* GunAs(UnkGroupedGun* gun) {
    if (!gun)
        return nullptr;
    return fn_710009d50c(gun->refl_GetDynamicClass(), Getter()) ? gun : nullptr;
}

// The last gun of all the groups with the given id, if it is of the getter's class.
template <const base::reflection::CClass* (*Getter)()>
static inline UnkGroupedGun* FindLastGun(const UnkGunGroups& groups, const base::global::CStrId& id) {
    UnkGroupedGun* found = nullptr;
    for (UnkGunGroup* group = groups.data; group != groups.data + groups.count; ++group) {
        for (UnkGroupedGun** it = group->data; it != group->data + group->count; ++it) {
            if ((*it)->id == id)
                found = GunAs<Getter>(*it);
        }
    }
    return found;
}

// Whether a search by groups goes on: nothing found yet and groups left.
static inline bool KeepSearching(const UnkGroupedGun* found, const UnkGunGroup* group, const UnkGunGroup* end) {
    return !found && group != end;
}

// `found` if it is set; else the same search, but only until a group has one.
template <const base::reflection::CClass* (*Getter)()>
static inline UnkGroupedGun* FindGunIfNone(UnkGroupedGun* found, const UnkGunGroups& groups,
                                           const base::global::CStrId& id) {
    for (UnkGunGroup* group = groups.data; KeepSearching(found, group, groups.data + groups.count); ++group) {
        for (UnkGroupedGun** it = group->data; it != group->data + group->count; ++it) {
            if ((*it)->id == id)
                found = GunAs<Getter>(*it);
        }
    }
    return found;
}
