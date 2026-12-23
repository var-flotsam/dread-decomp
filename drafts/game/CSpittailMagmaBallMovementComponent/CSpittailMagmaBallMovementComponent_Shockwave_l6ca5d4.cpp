// CSpittailMagmaBallMovementComponent's unit (tools/tu_map.py, unit 1069): fn_71006ca5d4 builds a shockwave-pool
// member (a random strength from the definition, the hit's position and edge), starts it for the ball's owner
// and files the result with the spawning CVulkranAIComponent. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CShockWavePoolComponent.h"
#include "game/CSpittailMagmaBallMovementComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/malloc.h"
#include "game/UnkPool_0x48.h"
#include "game/UnkShockWavePoolMember.h"
#include "game/UnkTU109.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU432.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::reflection::ReflectedObject;

extern "C" int rand();

extern CStrId g_unk_7172708910 __attribute__((visibility("hidden")));
extern CFilePathStrId g_unk_7172708918 __attribute__((visibility("hidden")));

template <class Tag>
struct UnkSlotArray;
struct UnkTag_710031da18;

// The shockwave member as this function fills it in (the member's own layout is in
// src/game/CShockWavePoolComponent/fn_71009f5730.cpp).
struct UnkShot_l6ca5d4 {
    u8 pad_0x0[0x8];
    u8 request[0x21];  // 0x8
    bool field_0x29;
    u8 pad_0x2a[0xbc - 0x2a];
    u32 field_0xbc;
    CStrId field_0xc0;
    u8 pad_0xc8[0x10c - 0xc8];
    base::math::Vector3 position;  // 0x10c
    bool field_0x118;
    f32 field_0x11c;
    f32 field_0x120;
    f32 field_0x124;
    f32 field_0x128;
    f32 field_0x12c;
    f32 field_0x130;
    u8 pad_0x134[0x150 - 0x134];
    CFilePathStrId field_0x150;
    u8 pad_0x158[0x188 - 0x158];
    WeakHandle* handle;  // 0x188
    bool field_0x190;
    u8 pad_0x191[0x1b0 - 0x191];
    CStrId field_0x1b0;
    u8 pad_0x1b8[0x204 - 0x1b8];
    bool field_0x204;
    f32 field_0x208;
    bool field_0x20c;
    u8 pad_0x20d[3];
    UnkSegment2D edge;  // 0x210
};
static_assert(__builtin_offsetof(UnkShot_l6ca5d4, edge) == 0x210, "layout");

// A freshly constructed member (fn_71009f5730).
struct UnkShotFresh_l6ca5d4 : UnkShockWavePoolMember {
    UnkShotFresh_l6ca5d4() { fn_71009f5730(reinterpret_cast<char*>(this)); }
    UnkShot_l6ca5d4* View() { return reinterpret_cast<UnkShot_l6ca5d4*>(this); }
};

UnkWeakTarget* fn_71009f81d8(UnkShockWavePoolMember* member, UnkWeakTarget* owner);

struct UnkShape_l6ca5d4;

struct UnkCollection_l6ca5d4 {
    virtual void vf_0();
    virtual void vf_1();
    virtual void vf_2();
    virtual s32 GetType();
    u8 pad_0x8[0xa0];
    UnkPool_0x48 polygons;  // 0xa8
};

struct UnkHolderShape_l6ca5d4 {
    u8 pad_0x0[0x158];
    UnkCollection_l6ca5d4* collection;
};

struct UnkHolderRef_l6ca5d4 {
    u8 pad_0x0[0x10];
    UnkHolderShape_l6ca5d4* shape;
};

// What the ball hit: the thing hit, the edge's handle and the point.
struct UnkHit_l6ca5d4 {
    UnkHolderRef_l6ca5d4* target;
    u8 pad_0x8[8];
    u32 edge;  // 0x10
    base::math::Vector3 point;  // 0x14
};

struct UnkDef_l6ca5d4 {
    u8 pad_0x0[0x134];
    f32 field_0x134;
    f32 field_0x138;
    f32 field_0x13c;
    f32 field_0x140;
    f32 field_0x144;
};

struct UnkHandlePtr_l6ca5d4 {
    WeakHandle* p = nullptr;
};

struct UnkHandleRef_l6ca5d4 {
    WeakHandle* p;
    explicit UnkHandleRef_l6ca5d4(WeakHandle* h) : p(h) {
        if (p)
            ++p->ref_count;
    }
    ~UnkHandleRef_l6ca5d4() {
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
};

struct UnkVulkranAI_l6ca5d4 {
    u8 pad_0x0[0x1610];
    UnkSource_7100286798* nav_source;  // 0x1610
    u8 pad_0x1618[0x14738 - 0x1618];
    base::global::CRntVector<UnkHandlePtr_l6ca5d4> shots;  // 0x14738
};

struct UnkSpittailActor_l6ca5d4 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
};

struct UnkSpittailLink_l6ca5d4 {
    u8 pad_0x0[0x10];
    UnkSpittailActor_l6ca5d4* actor;  // 0x10
};

struct UnkSpittailBall_l6ca5d4 {
    u8 pad_0x0[0x30];
    UnkWeakTarget* owner;  // 0x30
    u8 pad_0x38[0x230 - 0x38];
    UnkSpittailLink_l6ca5d4* spawner;  // 0x230
    u8 pad_0x238[0x5d8 - 0x238];
    bool done;  // 0x5d8
    u8 pad_0x5d9[7];
    UnkDef_l6ca5d4* def;  // 0x5e0
};

void fn_71006ca5d4(UnkSpittailMagmaBallMovement* ball, void* hit_arg) {
    UnkSpittailBall_l6ca5d4* self = reinterpret_cast<UnkSpittailBall_l6ca5d4*>(ball);
    UnkHit_l6ca5d4* hit = static_cast<UnkHit_l6ca5d4*>(hit_arg);
    f32 low = self->def->field_0x138;
    f32 high = self->def->field_0x134;
    f32 draw = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
    UnkShotFresh_l6ca5d4 shot;
    UnkShot_l6ca5d4* m = shot.View();
    AssignRef(&m->handle, GetWeakHandle(self->owner));
    f32 strength = low + (high - low) * draw;
    m->field_0x1b0 = *reinterpret_cast<const CStrId*>(reinterpret_cast<const char*>(&GameManagerIdTable()) + 0x2098);
    m->position = hit->point;
    m->field_0x118 = false;
    m->field_0x11c = strength;
    m->field_0x120 = self->def->field_0x13c;
    m->field_0x128 = self->def->field_0x140;
    m->field_0x12c = 2.0f;
    m->field_0x130 = self->def->field_0x144;
    m->field_0xc0 = g_unk_7172708910;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(m->request),
                  *reinterpret_cast<const f32*>(reinterpret_cast<const char*>(&g_tunable_char_class_attack_component) + 0x3b4));
    m->field_0xbc = 0x10000000;
    m->field_0x208 = 1.0f;
    m->field_0x29 = true;
    m->field_0x204 = true;
    m->field_0x20c = true;
    m->field_0x150 = g_unk_7172708918;
    UnkCollection_l6ca5d4* collection = hit->target->shape->collection;
    UnkCollection_l6ca5d4* polygons = collection->GetType() == 16 ? collection : nullptr;
    if (polygons) {
        const UnkPolygon2D* polygon =
            reinterpret_cast<const UnkPolygon2D*>(ResolveHandleToPoolSlot(&polygons->polygons, hit->edge));
        UnkSegment2D edge = polygon->Edge(hit->edge & 0xffff);
        fn_7100125b44(&m->edge, &edge);
    }
    m->field_0x190 = false;
    UnkWeakTarget* spawned = fn_71009f81d8(&shot, self->owner);
    UnkSpittailLink_l6ca5d4* link = self->spawner;
    if (link && link->actor) {
        ReflectedObject* o = link->actor->ai;
        if (o && fn_710009d50c(o->refl_GetDynamicClass(), fn_71006db2b8())) {
            UnkVulkranAI_l6ca5d4* ai = reinterpret_cast<UnkVulkranAI_l6ca5d4*>(o);
            *reinterpret_cast<u32*>(reinterpret_cast<u8*>(m) + 0x224) = fn_7100413fd0(ai->nav_source);
            base::global::CRntVector<UnkHandlePtr_l6ca5d4>& v = ai->shots;
            UnkHandleRef_l6ca5d4 ref(fn_7100d78378(spawned));
            u32 n = v.count;
            u32 capacity = v.capacity;
            if (capacity <= n && v.step != 0)
                capacity = v.GrownCapacity(n);
            if ((s32)n >= (s32)capacity)
                for (;;) {
                }
            fn_710031da18(reinterpret_cast<UnkSlotArray<UnkTag_710031da18>*>(&v), capacity);
            WeakHandle** slot = &v.data[v.count].p;
            __builtin_memset(slot, 0, sizeof(*slot));
            AssignRef(slot, ref.p);
            ++v.count;
        }
    }
    self->done = true;
}
