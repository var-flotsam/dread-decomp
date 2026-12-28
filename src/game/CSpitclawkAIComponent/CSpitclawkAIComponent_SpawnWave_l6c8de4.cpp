// CSpitclawkAIComponent's unit (tools/tu_map.py unit 1067): spawns a shock wave pool on the edge of the AI's
// area nearest the owner, while the owner's movement is in mode 1, and keeps the weak handle of what was
// spawned in the array at +0x146f8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <stdlib.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CShockWavePoolComponent.h"
#include "game/CSpitclawkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU432.h"
#include "game/malloc.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkShockWavePool_l9f81d8;
struct UnkPoolActor_l9f81d8;
ReflectedObject* fn_71009f81d8(UnkShockWavePool_l9f81d8* self, UnkPoolActor_l9f81d8* actor);

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172708648;
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_7172708640;

// The attack component's tunables (g_tunable_char_class_attack_component).
struct UnkAttackTunables_l6c8de4 {
    u8 pad_0x0[0x368];
    f32 pool_damage;  // 0x368
};

// The id table's string id at +0x2098.
struct UnkIdTableView_l6c8de4 {
    u8 pad_0x0[0x2098];
    CStrId field_0x2098;
};

// The shock wave pool description fn_71009f5730 builds and fn_71006c9404 destroys.
struct UnkPoolDesc_l6c8de4 {
    u8 pad_0x0[0x8];
    u8 request[0x21];  // 0x8
    bool field_0x29;
    u8 pad_0x2a[0xbc - 0x2a];
    u32 field_0xbc;
    base::global::StringPoolEntry* effect;  // 0xc0: a string id
    u8 pad_0xc8[0x10c - 0xc8];
    CVector3D position;  // 0x10c
    bool field_0x118;
    f32 speed;  // 0x11c
    f32 field_0x120;
    u8 pad_0x124[0x4];
    f32 field_0x128;
    f32 field_0x12c;
    f32 field_0x130;
    u8 pad_0x134[0x150 - 0x134];
    base::global::StringPoolEntry* path;  // 0x150: a file-path id
    u8 pad_0x158[0x188 - 0x158];
    WeakHandle* owner;  // 0x188
    bool field_0x190;
    u8 pad_0x191[0x1b0 - 0x191];
    base::global::StringPoolEntry* name;  // 0x1b0: a string id
    u8 pad_0x1b8[0x204 - 0x1b8];
    bool field_0x204;
    f32 field_0x208;
    bool field_0x20c;
    UnkSegment2D edge;  // 0x210

    UnkPoolDesc_l6c8de4() { fn_71009f5730(reinterpret_cast<char*>(this)); }
    ~UnkPoolDesc_l6c8de4() { fn_71006c9404(reinterpret_cast<UnkShockWavePoolMember*>(this)); }

    UnkRequest* Request() { return reinterpret_cast<UnkRequest*>(request); }
    CStrId& Effect() { return reinterpret_cast<CStrId&>(effect); }
    CFilePathStrId& Path() { return reinterpret_cast<CFilePathStrId&>(path); }
    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
};
static_assert(__builtin_offsetof(UnkPoolDesc_l6c8de4, position) == 0x10c, "layout");
static_assert(__builtin_offsetof(UnkPoolDesc_l6c8de4, owner) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkPoolDesc_l6c8de4, field_0x20c) == 0x20c, "layout");
static_assert(sizeof(UnkPoolDesc_l6c8de4) == 0x228, "layout");

// The Spitclawk's character class, the values this file reads.
struct UnkSpitclawkClass_l6c8de4 {
    u8 pad_0x0[0x520];
    f32 field_0x520;
    f32 field_0x524;
    f32 max_speed;  // 0x528
    f32 min_speed;  // 0x52c
};

struct UnkSpitclawkAI_l6c8de4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkPolygon2D area;  // 0x68
    u8 pad_0xb0[0x146f0 - 0xb0];
    UnkSpitclawkClass_l6c8de4* char_class;  // 0x146f0
    CRntVector<WeakHandle*> pools;          // 0x146f8
};
static_assert(__builtin_offsetof(UnkSpitclawkAI_l6c8de4, pools) == 0x146f8, "layout");

// A counted reference to a weak handle, held while it is appended.
struct UnkHandleRef_l6c8de4 {
    WeakHandle* handle;

    explicit UnkHandleRef_l6c8de4(WeakHandle* p) : handle(p) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHandleRef_l6c8de4() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

// A slot of the array: a counted reference to a weak handle.
struct UnkHandleSlot_l6c8de4 {
    WeakHandle* handle;

    void Assign(WeakHandle* p) {
        if (p) {
            ++p->ref_count;
            if (WeakHandle* old = handle) {
                if (--old->ref_count == 0)
                    old->vf_0x10();
            }
            handle = p;
        }
    }
};

static inline void Append(CRntVector<WeakHandle*>& list, const UnkHandleRef_l6c8de4& value) {
    u32 n = list.count;
    u32 new_capacity = list.capacity;
    if (new_capacity <= n && list.step != 0)
        new_capacity = list.GrownCapacity(n);
    // A capacity that doesn't grow past the count (no step) hangs, as in the original.
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_710031da18(reinterpret_cast<UnkSlotArray<UnkTag_710031da18>*>(&list), new_capacity);
    UnkHandleSlot_l6c8de4* slot = new (&list.data[list.count]) UnkHandleSlot_l6c8de4();
    slot->Assign(value.handle);
    ++list.count;
}

static inline u32 EdgeCount(const UnkPolygon2D* p) {
    return p->count - (!p->closed & (p->count != 0));
}

// The edge from vertex i to the next one (the first after the last).
static inline UnkSegment2D Edge(const UnkPolygon2D* p, u32 i) {
    const UnkPolygonVertex* v = &p->vertices[i];
    return UnkSegment2D(v->pos, (p->count - 1 == i ? p->vertices : &p->vertices[i + 1])->pos);
}

static inline f32 RandomBetween(f32 lo, f32 hi) {
    return lo + (f32)((rand() & 0x7fff) * (1.0 / 32767.0)) * (hi - lo);
}

static inline CVector3D Translation(const UnkActor* actor) {
    CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
    return v;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71006c8de4(UnkSpitclawkAI_l6c8de4* self) {
    auto* movement = static_cast<ReflectedObject*>(self->owner->field_0x1f0);
    if (movement)
        movement = fn_710009d50c(movement->refl_GetDynamicClass(), fn_71010c74e0()) ? movement : nullptr;
    if (fn_71010cc3a4(movement) != 1)
        return;

    auto* object = static_cast<ReflectedObject*>(self->owner->field_0x240);
    const CClass* type = object->refl_GetDynamicClass();
    fn_71006c8714();
    auto* ai = reinterpret_cast<UnkSpitclawkAI_l6c8de4*>(fn_710009d50c(type, &g_unk_7172708658) ? object : nullptr);
    UnkPolygon2D* area = &ai->area;
    if (EdgeCount(area) == 0)
        return;

    s32 edge = -1;
    f32 t = -1.0f;
    CVector2D closest = {0.0f, 0.0f};
    f32 distance = -1.0f;
    {
        CVector3D position = Translation(self->owner);
        CVector2D point;
        fn_710007b430(&point, &position);
        fn_7100117ba0(area, &point, &edge, &t, &closest, &distance, false, UnkPointFilter(), UnkEdgeVisitor());
    }

    f32 speed = RandomBetween(self->char_class->min_speed, self->char_class->max_speed);
    UnkPoolDesc_l6c8de4 desc;
    AssignRef(&desc.owner, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(self->owner)));
    desc.Name() = reinterpret_cast<const UnkIdTableView_l6c8de4&>(GameManagerIdTable()).field_0x2098;
    desc.position = Translation(self->owner);
    desc.field_0x118 = false;
    desc.speed = speed;
    desc.field_0x120 = 10.0f;
    desc.field_0x128 = self->char_class->field_0x520;
    desc.field_0x130 = self->char_class->field_0x524;
    desc.field_0x12c = 2.0f;
    UnkRequest* request = desc.Request();
    desc.Effect() = g_unk_7172708648;
    fn_71008c1538(request, reinterpret_cast<const UnkAttackTunables_l6c8de4&>(g_tunable_char_class_attack_component).pool_damage);
    desc.field_0xbc = 0x10000000;
    desc.field_0x29 = true;
    desc.field_0x204 = true;
    desc.field_0x208 = 1.0f;
    desc.field_0x20c = false;
    desc.Path() = g_unk_7172708640;
    {
        UnkSegment2D segment = Edge(area, edge);
        fn_7100125b44(&desc.edge, &segment);
    }
    desc.field_0x190 = false;
    ReflectedObject* spawned = fn_71009f81d8(reinterpret_cast<UnkShockWavePool_l9f81d8*>(&desc),
                                             reinterpret_cast<UnkPoolActor_l9f81d8*>(self->owner));
    if (spawned)
        Append(self->pools, UnkHandleRef_l6c8de4(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(spawned))));
}
