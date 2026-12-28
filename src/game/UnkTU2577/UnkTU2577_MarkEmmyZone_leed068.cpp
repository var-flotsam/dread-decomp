// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100eed068 marks every sub-area
// with a tracked actor inside the "LS_EmmyZone" logic shape, and names its emmy zone flag once it is inside.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkGameManager.h"
#include "game/UnkShapeHit_A5_b68.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2611.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

using base::global::CStrId;

struct UnkRefl_fn_7100a48b60;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_7100a48b60>(void*);

void fn_7100facb6c(UnkSubareaSetupState* self, u32 index, const CStrId* id);

struct UnkMaskMgr_leece10;  // the manager, as fn_7100eece10 declares this function

struct UnkZoneLogicShape_leed068 {
    u8 pad_0x0[0x30];
    void* field_0x30;
};

static inline base::math::CVector2D MakePoint_leed068(f32 x, f32 y) { return {x, y}; }

struct UnkBounds_leed068 {
    base::math::CVector3D min;
    base::math::CVector3D max;

    f32 CenterX() const { return (min.x + max.x) * 0.5f; }
    f32 CenterY() const { return (min.y + max.y) * 0.5f; }
};

struct UnkBoundsOwner_leed068 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBounds_leed068 GetBounds(void* transform);
    u8 field_0x8[8];
    UnkBounds_leed068 Bounds() { return GetBounds(field_0x8); }
};

struct UnkZoneActor_leed068 {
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
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void* vf_0x70();
    u8 pad_0x8[0x150];
    UnkBoundsOwner_leed068* field_0x158;
};
static_assert(__builtin_offsetof(UnkZoneActor_leed068, field_0x158) == 0x158, "layout");

// A reference-counted holder of a tracked actor.
struct UnkActorRef_leed068 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Destroy();
    u32 refs;
    UnkZoneActor_leed068* actor;
};

struct UnkActorRefPtr_leed068 {
    UnkActorRef_leed068* ptr;
    explicit UnkActorRefPtr_leed068(UnkActorRef_leed068* p) : ptr(p) { ++ptr->refs; }
    ~UnkActorRefPtr_leed068() {
        if (--ptr->refs == 0)
            ptr->Destroy();
    }
    UnkActorRef_leed068* operator->() const { return ptr; }
};

struct UnkTrackedKey_leed068 {
    u8 pad_0x0[0x30];
    u32 field_0x30;
    u32 field_0x34;
};

struct UnkTrackedNode_leed068 {
    UnkTrackedKey_leed068* key;
    UnkActorRef_leed068* value;
    u8 pad_0x10[0x10];
    UnkTrackedNode_leed068* next;
};

// The manager's actors by key: chained buckets hashed by the key's two words.
struct UnkTrackedMap_leed068 {
    UnkTrackedNode_leed068** buckets;
    u32 count;
    u32 bucket_count;

    UnkTrackedNode_leed068* Find(UnkTrackedKey_leed068* key) const {
        if (!count)
            return nullptr;
        u32 index = (key->field_0x30 ^ key->field_0x34) % bucket_count;
        UnkTrackedNode_leed068** slot = &buckets[index];
        if (!slot)
            return nullptr;
        for (UnkTrackedNode_leed068* node = *slot; node; node = node->next) {
            if (node->key == key)
                return node;
        }
        return nullptr;
    }
    bool Contains(UnkTrackedKey_leed068* key) const { return Find(key) != nullptr; }
};

struct UnkSubAreaRec_leed068 {
    u8 pad_0x0[0xb0];
    UnkTrackedKey_leed068** keys;  // 0xb0
    u32 key_count;                 // 0xb8
    u8 pad_0xbc[0xc4];
    bool inside_emmy_zone;  // 0x180
    u8 pad_0x181[0x7];
};
static_assert(sizeof(UnkSubAreaRec_leed068) == 0x188, "layout");

struct UnkSubAreaMgr_leed068 {
    u8 pad_0x0[0x860];
    UnkSubAreaRec_leed068* records;  // 0x860
    u32 record_count;                // 0x868
    u8 pad_0x86c[0x7c];
    UnkTrackedMap_leed068 actors;  // 0x8e8
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leed068, actors) == 0x8e8, "layout");

static inline UnkShapeTester_A5_b68* GetTester_leed068() {
    if (!g_unk_71726a47a0) {
        UnkShapeTester_A5_b68* t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return g_unk_71726a47a0;
}

// The object registered under a name, looked up with the given flags.
static inline void* FindObject_leed068(UnkGameManager* gm, const char* name, u64 length, u32 flags_value) {
    u64 id = StringCrc64(name, length);
    alignas(8) u32 flags = flags_value;  // in an 8-byte slot, as the other callers of fn_7100deba8c
    return fn_7100deba8c(gm, &id, &flags);
}

// Whether any tracked actor of the record's keys is inside the zone's shape (the last one that touches decides).
static inline bool AnyInside_leed068(UnkSubAreaMgr_leed068* self, UnkSubAreaRec_leed068* rec, void* zone_shape) {
    bool inside = false;
    for (UnkTrackedKey_leed068 **it = rec->keys, **end = rec->keys + rec->key_count; it != end; ++it) {
        if (!self->actors.Contains(*it))
            continue;
        UnkActorRefPtr_leed068 ref(self->actors.Find(*it)->value);
        UnkBoundsOwner_leed068* owner = ref->actor->field_0x158;
        UnkShapeTester_A5_b68* tester = GetTester_leed068();
        alignas(8) UnkColliderResult result =  // in an 8-byte slot, as the kind word above
            fn_7100d51368(tester, owner, ref->actor->vf_0x70(), zone_shape, g_unk_7101a1a680, nullptr, 0);
        if (result.bits & 1) {
            base::math::CVector2D centre =
                MakePoint_leed068(owner->Bounds().CenterX(), owner->Bounds().CenterY());
            UnkShapeHit_A5_b68 hit = fn_7100d572f8(tester, zone_shape, &centre, &g_unk_710164779c, 0);
            inside = hit.flags & 1;
        }
    }
    return inside;
}

void fn_7100eed068(UnkMaskMgr_leece10* mgr) {
    auto* self = reinterpret_cast<UnkSubAreaMgr_leed068*>(mgr);
    void* zone = FindObject_leed068(g_unk_7101d47310, "LS_EmmyZone", 11, g_unk_71727bebb8);
    if (!zone)
        return;
    UnkZoneLogicShape_leed068* logic =
        reinterpret_cast<UnkZoneLogicShape_leed068*>(base::reflection::refl_FindTyped<UnkRefl_fn_7100a48b60>(zone));
    void* zone_shape = logic->field_0x30;
    for (UnkSubAreaRec_leed068 *rec = self->records, *end = rec + self->record_count; rec != end; ++rec) {
        bool inside = AnyInside_leed068(self, rec, zone_shape);
        rec->inside_emmy_zone = inside;
        const CStrId* current = fn_7100fac818(reinterpret_cast<UnkSubArea*>(rec), 8);
        if (inside && current->data == &g_string_pool->empty) {
            CStrId id("m_inside_emmy_zone", true);
            fn_7100facb6c(reinterpret_cast<UnkSubareaSetupState*>(rec), 8, &id);
        }
    }
}
