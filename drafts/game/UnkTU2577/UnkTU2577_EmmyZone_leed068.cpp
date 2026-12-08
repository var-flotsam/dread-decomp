// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100eed068 marks every sub-area
// whose objects have one inside the "LS_EmmyZone" logic shape, and names its emmy zone flag once it is inside.
// Names and layouts are placeholders.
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

struct UnkRefl_fn_7100a48b60;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_7100a48b60>(void*);

struct UnkSubareaSetupState;
void fn_7100facb6c(UnkSubareaSetupState* self, u32 index, const base::global::CStrId* id);

struct UnkZoneLogicShape_leed068 {
    u8 pad_0x0[0x30];
    void* field_0x30;
};

struct UnkBounds_leed068 {
    base::math::CVector3D min;
    base::math::CVector3D max;
};

// The owner of an object's shape: its bounds come from a virtual getter given its own transform.
struct UnkShapeOwner_leed068 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBounds_leed068 vf_0x28(void* transform);
    u8 field_0x8[0x8];

    // The centre of its bounds in the plane.
    base::math::CVector2D Center() {
        UnkBounds_leed068 bx = vf_0x28(field_0x8);
        f32 x = (bx.min.x + bx.max.x) * 0.5f;
        UnkBounds_leed068 by = vf_0x28(field_0x8);
        f32 y = (by.min.y + by.max.y) * 0.5f;
        return {x, y};
    }
};

struct UnkShape_leed068 {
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
    UnkShapeOwner_leed068* field_0x158;
};
static_assert(__builtin_offsetof(UnkShape_leed068, field_0x158) == 0x158, "layout");

// A counted holder of an object's shape.
struct UnkShapeRef_leed068 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Delete();
    u32 refs;
    UnkShape_leed068* shape;
};

struct UnkZoneObject_leed068 {
    u8 pad_0x0[0x30];
    u32 field_0x30;
    u32 field_0x34;
};

struct UnkShapeNode_leed068 {
    UnkZoneObject_leed068* key;
    UnkShapeRef_leed068* value;
    u8 pad_0x10[0x10];
    UnkShapeNode_leed068* next;
};

struct UnkSubAreaRec_leed068 {
    u8 pad_0x0[0xb0];
    UnkZoneObject_leed068** objects;
    u32 object_count;
    u8 pad_0xbc[0xc4];
    bool field_0x180;
    u8 pad_0x181[0x7];
};
static_assert(sizeof(UnkSubAreaRec_leed068) == 0x188, "layout");

struct UnkSubAreaMgr_leed068 {
    u8 pad_0x0[0x860];
    UnkSubAreaRec_leed068* recs;
    u32 rec_count;
    u8 pad_0x86c[0x7c];
    UnkShapeNode_leed068** buckets;
    u32 count;
    u32 bucket_count;

    UnkShapeNode_leed068** Bucket(UnkZoneObject_leed068* key) {
        return &buckets[(key->field_0x30 ^ key->field_0x34) % bucket_count];
    }
    bool Contains(UnkZoneObject_leed068* key) {
        if (!count)
            return false;
        UnkShapeNode_leed068** bucket = Bucket(key);
        if (!bucket)
            return false;
        for (UnkShapeNode_leed068* n = *bucket; n; n = n->next) {
            if (n->key == key)
                return true;
        }
        return false;
    }
    UnkShapeRef_leed068* At(UnkZoneObject_leed068* key) {
        UnkShapeNode_leed068* n = *Bucket(key);
        while (n->key != key)
            n = n->next;
        return n->value;
    }
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leed068, buckets) == 0x8e8, "layout");

inline UnkShapeTester_A5_b68* GetTester_leed068() {
    if (!g_unk_71726a47a0) {
        UnkShapeTester_A5_b68* t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return g_unk_71726a47a0;
}

static inline void* FindObject_leed068(UnkGameManager* gm, const char* name, u64 length, u32 kind) {
    u64 id = StringCrc64(name, length);
    alignas(8) u32 flags = kind;
    return fn_7100deba8c(gm, &id, &flags);
}

void fn_7100eed068(UnkSubAreaMgr_leed068* self) {
    void* zone = FindObject_leed068(g_unk_7101d47310, "LS_EmmyZone", 11, g_unk_71727bebb8);
    if (!zone)
        return;
    UnkZoneLogicShape_leed068* logic =
        reinterpret_cast<UnkZoneLogicShape_leed068*>(base::reflection::refl_FindTyped<UnkRefl_fn_7100a48b60>(zone));
    void* other = logic->field_0x30;
    UnkSubAreaRec_leed068* end = self->recs + self->rec_count;
    for (UnkSubAreaRec_leed068* rec = self->recs; rec != end; ++rec) {
        bool inside = false;
        for (UnkZoneObject_leed068** it = rec->objects; it != rec->objects + rec->object_count; ++it) {
            if (!self->Contains(*it))
                continue;
            UnkShapeRef_leed068* ref = self->At(*it);
            ++ref->refs;
            UnkShapeOwner_leed068* owner = ref->shape->field_0x158;
            UnkShapeTester_A5_b68* tester = GetTester_leed068();
            UnkColliderResult result =
                fn_7100d51368(tester, owner, ref->shape->vf_0x70(), other, g_unk_7101a1a680, nullptr, 0);
            if (result.bits & 1) {
                base::math::CVector2D pos = owner->Center();
                UnkShapeHit_A5_b68 hit = fn_7100d572f8(tester, other, &pos, &g_unk_710164779c, 0);
                inside = hit.flags & 1;
            }
            if (--ref->refs == 0)
                ref->Delete();
        }
        rec->field_0x180 = inside;
        const base::global::CStrId* flag = fn_7100fac818(reinterpret_cast<UnkSubArea*>(rec), 8);
        if (inside && flag->data == &g_string_pool->empty) {
            base::global::CStrId name("m_inside_emmy_zone", true);
            fn_7100facb6c(reinterpret_cast<UnkSubareaSetupState*>(rec), 8, &name);
        }
    }
}
