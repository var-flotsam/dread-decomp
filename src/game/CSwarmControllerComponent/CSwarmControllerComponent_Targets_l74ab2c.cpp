// CSwarmControllerComponent unit (tools/tu_map.py unit 1163): plays the swarm's pending sound at the mean
// of the positions gathered for it, then returns every group's member weight and weighted centre.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/snd/SoundHandle.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/UnkSwarmRecord_l74b1ec.h"
#include "game/UnkTU1161.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU32.h"
#include "game/UnkVec3Result.h"
#include "types.h"

#include <new>

using base::global::CRntVector;
using base::global::StringPoolEntry;
using base::math::CVector3D;

struct UnkEntityWithSound;

UnkSwarmRecord_l74b1ec* fn_710074b1ec(base::global::CRntVector<UnkSwarmRecord_l74b1ec>* self, u32 index);

// What a record holds here: the group's total weight and its weighted centre.
struct UnkSwarmCentre_l74ab2c {
    u32 weight;
    CVector3D centre;
};

// The player's sound call (src/game/CEntity_2.cpp), as called here: with flags last.
using UnkPlayAtFn_l74ab2c = base::snd::SoundHandle (*)(UnkEntityWithSound*, const UnkStrIdPathPair*, void*, void*, u32);

// A sound: its id, its file path and the resource they resolve to, each counted.
struct UnkSound_l74ab2c {
    StringPoolEntry* id;
    StringPoolEntry* path;
    base::core::CAsset* resource;

    UnkSound_l74ab2c() {
        id = base::global::CStrId::Empty().data;
        if (&g_string_pool->empty != id)
            ++id->ref_count;
        path = g_empty_file_path_id.data;
        if (&g_file_path_pool->empty != path)
            ++path->ref_count;
        resource = nullptr;
    }
    UnkSound_l74ab2c(const UnkSound_l74ab2c& other) {
        id = other.id;
        if (&g_string_pool->empty != id)
            ++id->ref_count;
        path = other.path;
        if (&g_file_path_pool->empty != path)
            ++path->ref_count;
        resource = nullptr;
        if (base::core::CAsset* r = other.resource) {
            ++r->ref_count;
            resource = r;
        }
    }
    ~UnkSound_l74ab2c() { fn_7100026f70(reinterpret_cast<UnkIdPair*>(this)); }

    UnkSound_l74ab2c& operator=(UnkSound_l74ab2c&& other) {
        fn_7100027118(reinterpret_cast<base::core::CAssetLink*>(this), reinterpret_cast<base::core::CAssetLink*>(&other));
        return *this;
    }

    bool IsSet() const { return id != &g_string_pool->empty && path != &g_file_path_pool->empty; }
};
static_assert(sizeof(UnkSound_l74ab2c) == 0x18, "UnkSound_l74ab2c layout");

struct UnkSwarmSettings_l74ab2c {
    u8 pad_0x0[0x88];
    s32 field_0x88;  // the most members the second sound is for
    u8 pad_0x8c[0x2a0 - 0x8c];
    UnkSound_l74ab2c field_0x2a0;  // for a single member
    UnkSound_l74ab2c field_0x2b8;  // for up to field_0x88 members
    UnkSound_l74ab2c field_0x2d0;  // otherwise
};
static_assert(__builtin_offsetof(UnkSwarmSettings_l74ab2c, field_0x2d0) == 0x2d0, "UnkSwarmSettings_l74ab2c layout");

struct UnkSwarmMember_l74ab2c {
    u8 pad_0x0[0xe0];
    u32 weight;  // 0xe0
};

// The shape of fn_71007410a4's result.
struct UnkSwarmGroup_l74ab2c {
    UnkSwarmMember_l74ab2c** members;
    u32 count;
};

struct UnkSwarmGroupLists_l74ab2c {
    void* data;
    u32 count;
};

struct UnkSwarmController_l74ab2c {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* owner;  // 0x30
    u8 pad_0x38[0x190 - 0x38];
    CVector3D sound_position;  // 0x190, a sum of field_0x258 positions until played
    u8 pad_0x19c[0x1a8 - 0x19c];
    UnkSwarmGroupLists_l74ab2c groups;  // 0x1a8
    u8 pad_0x1b8[0x1e0 - 0x1b8];
    UnkSwarmSettings_l74ab2c* settings;  // 0x1e0
    u8 pad_0x1e8[0x258 - 0x1e8];
    s32 field_0x258;  // how many positions the sum holds
};
static_assert(__builtin_offsetof(UnkSwarmController_l74ab2c, field_0x258) == 0x258, "UnkSwarmController_l74ab2c layout");

// Sets the count to n, value-initialising the new records.
static inline void SetCount(CRntVector<UnkSwarmRecord_l74b1ec>& v, u32 n) {
    v.Reserve(n);
    u32 old = v.count;
    if (old < n) {
        for (u32 i = old; i < n; ++i)
            new (&v.data[i]) UnkSwarmRecord_l74b1ec();
        v.count = n;
    } else if (old > n) {
        v.count = n;
    }
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
CRntVector<UnkSwarmRecord_l74b1ec> fn_710074ab2c(UnkSwarmController_l74ab2c* self) {
    if (self->field_0x258 > 0) {
        f32 n = (f32)self->field_0x258;
        self->sound_position.x /= n;
        self->sound_position.y /= n;
        self->sound_position.z /= n;
        UnkSound_l74ab2c sound;
        UnkSwarmSettings_l74ab2c* settings;
        if (self->field_0x258 == 1 && UnkSound_l74ab2c(self->settings->field_0x2a0).IsSet()) {
            sound = UnkSound_l74ab2c(self->settings->field_0x2a0);
        } else if (self->field_0x258 >= 2 && self->field_0x258 <= (settings = self->settings)->field_0x88 &&
                   UnkSound_l74ab2c(settings->field_0x2b8).IsSet()) {
            sound = UnkSound_l74ab2c(self->settings->field_0x2b8);
        } else if (UnkSound_l74ab2c(self->settings->field_0x2d0).IsSet()) {
            sound = UnkSound_l74ab2c(self->settings->field_0x2d0);
        }
        reinterpret_cast<UnkPlayAtFn_l74ab2c>(&fn_7100d7c42c)(
            self->owner, reinterpret_cast<const UnkStrIdPathPair*>(&sound), &self->sound_position, nullptr, 0);
    }
    self->field_0x258 = 0;
    self->sound_position.x = g_unk_710164779c.x;
    self->sound_position.y = g_unk_710164779c.y;
    self->sound_position.z = g_unk_710164779c.z;

    u32 count = self->groups.count;
    CRntVector<UnkSwarmRecord_l74b1ec> result(0xf);
    SetCount(result, count);
    result.grow_on_access = false;
    for (u32 i = 0; i < count; ++i) {
        UnkSwarmGroup_l74ab2c* group =
            reinterpret_cast<UnkSwarmGroup_l74ab2c*>(fn_71007410a4(reinterpret_cast<UnkArray_fs*>(&self->groups), i));
        UnkSwarmCentre_l74ab2c* record = reinterpret_cast<UnkSwarmCentre_l74ab2c*>(fn_710074b1ec(&result, i));
        record->weight = 0;
        record->centre.x = g_unk_710164779c.x;
        record->centre.y = g_unk_710164779c.y;
        record->centre.z = g_unk_710164779c.z;
        u32 members = group->count;
        for (u32 j = 0; j < members; ++j) {
            if (!group->members[j])
                continue;
            u32 weight = group->members[j]->weight;
            record->weight += weight;
            UnkVec3Result p = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(group->members[j]));
            f32 w = (f32)weight;
            f32 x = p.x * w;
            f32 y = p.y * w;
            f32 z = p.z * w;
            record->centre.x = x + record->centre.x;
            record->centre.y = y + record->centre.y;
            record->centre.z = z + record->centre.z;
        }
        f32 total = (f32)record->weight;
        record->centre.x /= total;
        record->centre.y /= total;
        record->centre.z /= total;
    }
    return result;
}
