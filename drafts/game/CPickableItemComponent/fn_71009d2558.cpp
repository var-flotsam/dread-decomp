// CPickableItemComponent unit (tools/tu_map.py unit 1493): fn_71009d2558 restores the pickable's state from a
// blackboard (its "PickedUp" flags, the tank counter) and then hides it, or hooks it to the breakable
// vignettes that cover it. Names and layouts are placeholders.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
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
void fn_71009d4418(void* root, UnkTree_9cf440* tree);
char* fn_7100762b74();
u32 fn_71009d4b80(char* p0, char* p1);

struct UnkEntityState;
struct UnkStruct_71002334fc;
struct UnkSpawnGroupKey;
extern u64 g_unk_717273ffc8 __attribute__((visibility("hidden")));
extern UnkProperty g_unk_717273fe30;

// An entry registered with its root (fn_71009d4418 adds it, fn_71009d3dc4 removes it).
struct UnkPickEntry_ovb0094 {
    void* root;
    void* field_0x8;
    void* field_0x10;

    UnkPickEntry_ovb0094() : root(nullptr), field_0x8(nullptr), field_0x10(nullptr) {}
    void Reset() {
        if (root) {
            fn_71009d3dc4(root, reinterpret_cast<UnkTree_9cf440*>(this));
            root = nullptr;
        }
        field_0x8 = nullptr;
        field_0x10 = nullptr;
    }
    UnkPickEntry_ovb0094(UnkPickEntry_ovb0094& other)
        : root(other.root), field_0x8(other.field_0x8), field_0x10(other.field_0x10) {
        other.Reset();
        if (root)
            fn_71009d4418(root, reinterpret_cast<UnkTree_9cf440*>(this));
    }
    ~UnkPickEntry_ovb0094() { Reset(); }
};

using UnkPickPool_ovb0094 = base::global::CRntSmallDictionary<u64, UnkPickEntry_ovb0094>;

UnkPickEntry_ovb0094* fn_71009d4940(UnkPickPool_ovb0094* self, const u64& key, UnkPickEntry_ovb0094& value);

// Hooks the entry to `signal`, dropping the one it was hooked to.
static inline void Connect(UnkPickEntry_ovb0094* entry, void* signal) {
    if (entry->root) {
        fn_71009d3dc4(entry->root, reinterpret_cast<UnkTree_9cf440*>(entry));
        entry->root = nullptr;
    }
    entry->root = signal;
    fn_71009d4418(entry->root, reinterpret_cast<UnkTree_9cf440*>(entry));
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
    virtual bool Contains(const CVector2D* point);
};

struct UnkVignette_l9d2558 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x10];
    u64 key;  // 0x18
    u8 pad_0x20[0x10];
    UnkVignetteShape_l9d2558* shape;  // 0x30
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a[0x26];
    u8 signal[0x8];  // 0x60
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

struct UnkPickOwner_l9d2558 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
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
    UnkPickPool_ovb0094 pool;  // 0x138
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
static inline const UnkQualifiedId& Qid(UnkPropertyEx<>& item) {
    UnkQualifiedId& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

// Reads the flag under the property into `out`.
static inline void ReadFlag(UnkPickable_l9d2558* self, CBlackboard* blackboard, const CStrId& section_id,
                            const UnkProperty& property, bool* out) {
    u64 index = self->IndexOf(property);
    UnkPickValue_l9d2558* values = self->values;
    if (CBlackboard::CSection* section = fn_7101047270(blackboard, section_id))
        fn_710006d11c(section, &values[index].id, out);
}

// Stores false under "PickedUp" when the section holds no value for it yet.
static inline void StoreNotPicked(UnkPickable_l9d2558* self, CBlackboard* blackboard, const CStrId& section_id) {
    u64 index = self->IndexOf(g_unk_717273fe08);
    if (fn_71010474f4(blackboard, section_id, self->values[index].id))
        return;
    index = self->IndexOf(g_unk_717273fe08);
    UnkPickValue_l9d2558* values = self->values;
    bool value = false;
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, section_id)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v = {base::reflection::ValueType<bool>(), &value};
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(&values[index].id), &v);
        }
    }
}

static inline bool IsVignette(base::reflection::ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_710076238c());
}

// Whether the shape covers the point a little above the owner's position.
static inline bool Covers(UnkVignetteShape_l9d2558* shape, const UnkPickOwner_l9d2558* owner) {
    CVector3D position = {owner->x, owner->y, owner->z};
    CVector2D v;
    fn_710007b430(&v, &position);
    CVector2D point = {v.x + 0.0f, v.y + 50.0f};
    return shape->Contains(&point);
}

void fn_71009d2558(UnkPickable_l9d2558* self, CBlackboard* blackboard) {
    CStrId section_id = fn_71011a2fbc(g_unk_7101d47310->field_0x608);
    ReadFlag(self, blackboard, section_id, g_unk_717273fe30, &self->field_0x1b2);
    self->picked = false;
    ReadFlag(self, blackboard, section_id, g_unk_717273fe08, &self->picked);
    const UnkQualifiedId& tank = Qid(g_unk_71727590f8);
    if (self->item.data == tank.id.data) {
        // Counts one more tank picked up in the game's own blackboard.
        UnkGameManager* manager = g_unk_7101d47310;
        s32 count = 0;
        CBlackboard* game_blackboard = &manager->field_0x968;
        CStrId game_section_id = fn_7100dfbda4(manager, *fn_7100de9bf8(manager));
        {
            const UnkQualifiedId& name = Qid(g_unk_7172759138);
            if (CBlackboard::CSection* section = fn_7101047270(game_blackboard, game_section_id))
                fn_7100395a30(section, &name.id, &count);
        }
        ++count;
        const UnkQualifiedId& name = Qid(g_unk_7172759138);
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
            StoreNotPicked(self, blackboard, section_id);
        }
    } else {
        self->pool.Clear();
        bool covered = false;
        UnkVignetteList_l9d2558* list = reinterpret_cast<UnkVignetteList_l9d2558*>(fn_7100762b74());
        for (UnkVignetteNode_l9d2558 **it = list->data, **end = it + list->count; it != end; ++it) {
            if (!*it)
                continue;
            UnkVignette_l9d2558* vignette = (*it)->component;
            if (!vignette || !IsVignette(vignette))
                continue;
            if (!Covers(vignette->shape, self->owner))
                continue;
            covered = !vignette->field_0x39;
            u64 key = vignette->key;
            UnkPickEntry_ovb0094 entry;
            UnkPickEntry_ovb0094* added = fn_71009d4940(&self->pool, key, entry);
            added->field_0x8 = self;
            added->field_0x10 = reinterpret_cast<void*>(&fn_71009d4b80);
            Connect(added, vignette->signal);
        }
        if (covered)
            StoreNotPicked(self, blackboard, section_id);
    }
}
