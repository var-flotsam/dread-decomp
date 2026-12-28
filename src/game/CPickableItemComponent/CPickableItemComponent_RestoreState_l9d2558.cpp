// CPickableItemComponent unit (tools/tu_map.py unit 1493): fn_71009d2558 restores the pickable's state from a
// blackboard (its "PickedUp" flags, the tank counter) and then hides it, or hooks it to the breakable
// vignettes that cover it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBreakableVignetteComponent.h"
#include "game/CPickableItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU341.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkTree_9cf440;
u32 fn_71009d4b80(char* p0, char* p1);

struct UnkPickableSpringBall_ov110;
struct UnkEntityState;
struct UnkStruct_71002334fc;
struct UnkSpawnGroupKey;

// An entry registered with its root (fn_71009d4418 adds it, fn_71009d3dc4 removes it).
struct UnkTree_9cf440 {
    base::DeferredSet<void>* root;
    void* field_0x8;
    void* field_0x10;

    void Clear() {
        if (root) {
            fn_71009d3dc4(root, this);
            root = nullptr;
        }
        field_0x8 = nullptr;
        field_0x10 = nullptr;
    }
};

// The entries by key.
struct UnkPickPool_l9d2558 {
    UnkTree_9cf440* data;
    u64* keys;
    u32 count;
    u8 pad_0x14[0x14];

    void Clear() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].Clear();
        }
        count = 0;
    }
};

struct UnkPickEntry_ovb0094;
using UnkPickPool_ovb0094 = base::global::CRntSmallDictionary<u64, UnkPickEntry_ovb0094>;

UnkPickEntry_ovb0094* fn_71009d4940(UnkPickPool_ovb0094* self, const u64& key, UnkPickEntry_ovb0094& value);

// Adds an entry that is hooked to nothing yet.
static inline UnkTree_9cf440* AddEntry_71009d2558(UnkPickPool_l9d2558* pool, const u64& key) {
    UnkTree_9cf440 empty = {nullptr, nullptr, nullptr};
    UnkPickEntry_ovb0094* added = fn_71009d4940(reinterpret_cast<UnkPickPool_ovb0094*>(pool), key,
                                                reinterpret_cast<UnkPickEntry_ovb0094&>(empty));
    empty.Clear();
    return reinterpret_cast<UnkTree_9cf440*>(added);
}

// Hooks the entry to `signal`, dropping the one it was hooked to.
static inline void Connect_71009d2558(UnkTree_9cf440* entry, base::DeferredSet<void>* signal) {
    if (entry->root) {
        fn_71009d3dc4(entry->root, entry);
        entry->root = nullptr;
    }
    entry->root = signal;
    fn_71009d4418(entry->root, entry);
}

struct UnkVignetteShape_l9d2558 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual bool Contains(const CVector2D& point);
};

struct UnkVignette_l9d2558 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x10];
    u64 key;  // 0x18
    u8 pad_0x20[0x10];
    UnkVignetteShape_l9d2558* shape;  // 0x30
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a[0x26];
    base::DeferredSet<void> signal;  // 0x60
};
static_assert(__builtin_offsetof(UnkVignette_l9d2558, signal) == 0x60, "UnkVignette_l9d2558 layout");

struct UnkVignetteNode_l9d2558 {
    u8 pad_0x0[0x10];
    UnkVignette_l9d2558* component;  // 0x10
};

struct UnkVignetteList_l9d2558 {
    UnkVignetteNode_l9d2558** data;
    u32 count;
};

// The point a position has in the plane the game is played in.
struct UnkPlanePoint_l9d2558 : CVector2D {
    explicit UnkPlanePoint_l9d2558(const CVector3D& position) { fn_710007b430(this, &position); }
};

static inline CVector2D Offset_71009d2558(const CVector2D& point, f32 x, f32 y) {
    return {point.x + x, point.y + y};
}

struct UnkPickOwner_l9d2558 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64

    CVector3D Position() const { return {x, y, z}; }
};

struct UnkPickValue_l9d2558 {
    CStrId id;
    u64 field_0x8;
};

struct UnkPickable_l9d2558 {
    u8 pad_0x0[0x18];
    UnkPickOwner_l9d2558* owner;  // 0x18
    u8 pad_0x20[0x10];
    void* entity;  // 0x30
    u8 pad_0x38[0xf3];
    bool picked;  // 0x12b
    u8 pad_0x12c[0x4];
    void* tile;                // 0x130
    UnkPickPool_l9d2558 pool;  // 0x138
    u8 pad_0x160[0x18];
    UnkPickValue_l9d2558* values;  // 0x178
    u64* keys;                     // 0x180
    u32 count;                     // 0x188
    u8 pad_0x18c[0x14];
    CStrId item;  // 0x1a0
    u8 pad_0x1a8[0xa];
    bool field_0x1b2;
    bool registered;  // 0x1b3

    // The position of the property's name in the key list, or the count when it is not there.
    u64 IndexOf(const UnkProperty& property) const {
        u64 index = 0;
        u32 n = count;
        if (n) {
            const u64* k = keys;
            u64 key = (u64)property.name.data;
            for (; index != n; ++index) {
                if (k[index] == key)
                    break;
            }
        }
        return index;
    }

    void Unregister() {
        if (tile && registered) {
            fn_7100de9730(g_unk_7101d47310, reinterpret_cast<UnkSpawnGroupKey*>(&g_unk_717273ffc8), this);
            registered = false;
        }
    }
};
static_assert(__builtin_offsetof(UnkPickable_l9d2558, pool) == 0x138, "UnkPickable_l9d2558 layout");
static_assert(__builtin_offsetof(UnkPickable_l9d2558, item) == 0x1a0, "UnkPickable_l9d2558 layout");
static_assert(__builtin_offsetof(UnkPickable_l9d2558, registered) == 0x1b3, "UnkPickable_l9d2558 layout");

// The property's qualified id, built on first use.
static inline const CGameBBPropID& Qid_71009d2558(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

// Reads the flag under the property into `out`.
static inline void ReadFlag_71009d2558(UnkPickable_l9d2558* self, CBlackboard* blackboard, const CStrId& section_id,
                            const UnkProperty& property, bool* out) {
    u64 index = self->IndexOf(property);
    UnkPickValue_l9d2558* values = self->values;
    if (CBlackboard::CSection* section = fn_7101047270(blackboard, section_id))
        fn_710006d11c(section, &values[index].id, out);
}

// Stores false under "PickedUp" when the section holds no value for it yet.
static inline void StoreNotPicked_71009d2558(UnkPickable_l9d2558* self, CBlackboard* blackboard,
                                               const CStrId& section_id) {
    u64 index = self->IndexOf(g_unk_717273fe08);
    if (fn_71010474f4(blackboard, section_id, self->values[index].id))
        return;
    index = self->IndexOf(g_unk_717273fe08);
    const CStrId& name = self->values[index].id;
    bool value = false;
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, section_id)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v = {base::reflection::ValueType<bool>(), &value};
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name)), &v);
        }
    }
}

static inline bool IsVignette_71009d2558(base::reflection::ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_710076238c());
}

void fn_71009d2558(UnkPickableSpringBall_ov110* pickable, CBlackboard* blackboard) {
    UnkPickable_l9d2558* self = reinterpret_cast<UnkPickable_l9d2558*>(pickable);
    CStrId section_id = fn_71011a2fbc(g_unk_7101d47310->field_0x608);
    ReadFlag_71009d2558(self, blackboard, section_id, g_unk_717273fe30, &self->field_0x1b2);
    self->picked = false;
    ReadFlag_71009d2558(self, blackboard, section_id, g_unk_717273fe08, &self->picked);
    const CGameBBPropID& tank = Qid_71009d2558(g_unk_71727590f8);
    if (self->item.data == tank.id.data) {
        // Counts one more tank picked up in the game's own blackboard.
        UnkGameManager* manager = g_unk_7101d47310;
        s32 count = 0;
        CBlackboard* game_blackboard = &manager->field_0x968;
        CStrId game_section_id = fn_7100dfbda4(manager, *fn_7100de9bf8(manager));
        {
            const CGameBBPropID& name = Qid_71009d2558(g_unk_7172759138);
            if (CBlackboard::CSection* section = fn_7101047270(game_blackboard, game_section_id))
                fn_7100395a30(section, &name.id, &count);
        }
        ++count;
        const CGameBBPropID& name = Qid_71009d2558(g_unk_7172759138);
        if (CBlackboard::CSection* section = fn_71010472e0(game_blackboard, game_section_id)) {
            if (!game_blackboard->field_0xe8) {
                UnkTypedValue v = {base::reflection::ValueType<int>(), &count};
                fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name.id)), &v);
            }
        }
    }

    if (self->field_0x1b2) {
        self->Unregister();
        fn_7100232864(static_cast<UnkEntityState*>(self->entity), false);
    } else if (self->tile) {
        if (self->picked) {
            self->Unregister();
        } else {
            fn_71002334fc(static_cast<UnkStruct_71002334fc*>(self->entity), false);
            fn_7100232864(static_cast<UnkEntityState*>(self->entity), false);
            StoreNotPicked_71009d2558(self, blackboard, section_id);
        }
    } else {
        self->pool.Clear();
        bool covered = false;
        UnkVignetteList_l9d2558* list = reinterpret_cast<UnkVignetteList_l9d2558*>(fn_7100762b74());
        for (UnkVignetteNode_l9d2558 **it = list->data, **end = it + list->count; it != end; ++it) {
            if (*it) {
                UnkVignette_l9d2558* vignette = (*it)->component;
                // The shape has to cover the point a little above the owner's position.
                if (vignette && IsVignette_71009d2558(vignette) &&
                    vignette->shape->Contains(
                        Offset_71009d2558(UnkPlanePoint_l9d2558(self->owner->Position()), 0.0f, 50.0f))) {
                    covered = !vignette->field_0x39;
                    u64 key = vignette->key;
                    UnkTree_9cf440* added = AddEntry_71009d2558(&self->pool, key);
                    added->field_0x8 = self;
                    added->field_0x10 = reinterpret_cast<void*>(&fn_71009d4b80);
                    Connect_71009d2558(added, &vignette->signal);
                }
            }
        }
        if (covered)
            StoreNotPicked_71009d2558(self, blackboard, section_id);
    }
}
