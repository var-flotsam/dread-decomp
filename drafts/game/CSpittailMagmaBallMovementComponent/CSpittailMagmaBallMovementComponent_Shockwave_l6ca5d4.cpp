// CSpittailMagmaBallMovementComponent's unit (tools/tu_map.py, unit 1069): the ball starts a shock wave where
// it hit. The wave is described from the ball's definition (a random size), the hit's point and the edge hit,
// spawned from the owner's pool, and its handle is filed with the spawning Vulkran's AI.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
#include "game/UnkPool_0x48.h"
#include "game/UnkShockWavePoolMember.h"
#include "game/UnkTU109.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU432.h"
#include "game/malloc.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::reflection::ReflectedObject;

extern "C" int rand();

extern CStrId g_unk_7172708910 __attribute__((visibility("hidden")));
extern CFilePathStrId g_unk_7172708918 __attribute__((visibility("hidden")));

struct UnkShockWavePool_l9f81d8;
struct UnkPoolActor_l9f81d8;
ReflectedObject* fn_71009f81d8(UnkShockWavePool_l9f81d8* self, UnkPoolActor_l9f81d8* actor);

struct UnkPoint_l6ca5d4 {
    f32 x, y, z;
};

// The attack component's tunables (g_tunable_char_class_attack_component).
struct UnkAttackTunables_l6ca5d4 {
    u8 pad_0x0[0x3b4];
    f32 ball_damage;  // 0x3b4: fDamageSpittailAcid
};

// The id table's string id at +0x2098.
struct UnkIdTableView_l6ca5d4 {
    u8 pad_0x0[0x2098];
    CStrId shockwave_pool;
};

// The shock wave pool's description fn_71009f5730 builds and fn_71006c9404 destroys.
struct UnkPoolWaveDesc_l6ca5d4 {
    u8 pad_0x0[0x8];
    u8 damage[0x21];  // 0x8
    bool field_0x29;
    u8 pad_0x2a[0xbc - 0x2a];
    u32 field_0xbc;
    base::global::StringPoolEntry* effect;  // 0xc0: a string id
    u8 pad_0xc8[0x10c - 0xc8];
    UnkPoint_l6ca5d4 position;  // 0x10c
    bool field_0x118;
    f32 size;  // 0x11c
    f32 field_0x120;
    f32 field_0x124;
    f32 field_0x128;
    f32 field_0x12c;
    f32 field_0x130;
    u8 pad_0x134[0x150 - 0x134];
    base::global::StringPoolEntry* model;  // 0x150: a file path id
    u8 pad_0x158[0x188 - 0x158];
    WeakHandle* owner;  // 0x188
    bool tinted;        // 0x190
    u8 pad_0x191[0x1b0 - 0x191];
    base::global::StringPoolEntry* name;  // 0x1b0: a string id
    u8 pad_0x1b8[0x204 - 0x1b8];
    bool field_0x204;
    f32 field_0x208;
    bool field_0x20c;
    u8 pad_0x20d[3];
    UnkSegment2D edge;  // 0x210
    u32 field_0x224;

    UnkPoolWaveDesc_l6ca5d4() { fn_71009f5730(reinterpret_cast<char*>(this)); }
    ~UnkPoolWaveDesc_l6ca5d4() { fn_71006c9404(reinterpret_cast<UnkShockWavePoolMember*>(this)); }

    CStrId& Effect() { return reinterpret_cast<CStrId&>(effect); }
    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
    CFilePathStrId& Model() { return reinterpret_cast<CFilePathStrId&>(model); }
};
static_assert(__builtin_offsetof(UnkPoolWaveDesc_l6ca5d4, edge) == 0x210, "layout");
static_assert(sizeof(UnkPoolWaveDesc_l6ca5d4) == 0x228, "layout");

struct UnkCollection_l6ca5d4 {
    virtual void vf_0();
    virtual void vf_1();
    virtual void vf_2();
    virtual s32 GetType();
    u8 pad_0x8[0xa0];
    UnkPool_0x48 polygons;  // 0xa8
};

struct UnkHitShape_l6ca5d4 {
    u8 pad_0x0[0x158];
    UnkCollection_l6ca5d4* collection;  // 0x158
};

struct UnkHitTarget_l6ca5d4 {
    u8 pad_0x0[0x10];
    UnkHitShape_l6ca5d4* shape;  // 0x10
};

// The edge of `polygon` that starts at `vertex`; the last one ends at the first vertex.
static inline UnkSegment2D EdgeFrom(const UnkPolygon2D* polygon, u32 vertex) {
    const UnkPolygonVertex* vertices = polygon->vertices;
    const UnkPolygonVertex& start = vertices[vertex];
    const UnkPolygonVertex& next = vertices[vertex + 1];
    return UnkSegment2D(start.pos, polygon->count - 1 == vertex ? vertices[0].pos : next.pos);
}

// What the ball hit: the thing hit, the edge's handle and the point.
struct UnkBallHit_l6ca5d4 {
    UnkHitTarget_l6ca5d4* target;
    u8 pad_0x8[8];
    u32 edge;                // 0x10
    UnkPoint_l6ca5d4 point;  // 0x14
};

struct UnkBallDef_l6ca5d4 {
    u8 pad_0x0[0x134];
    f32 max_size;  // 0x134
    f32 min_size;  // 0x138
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
    base::global::CRntVector<UnkHandlePtr_l6ca5d4> waves;  // 0x14738
};

struct UnkSpawnerActor_l6ca5d4 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
};

struct UnkSpawnerLink_l6ca5d4 {
    u8 pad_0x0[0x10];
    UnkSpawnerActor_l6ca5d4* actor;  // 0x10
};

struct UnkSpittailBall_l6ca5d4 {
    u8 pad_0x0[0x30];
    UnkWeakTarget* owner;  // 0x30
    u8 pad_0x38[0x230 - 0x38];
    UnkSpawnerLink_l6ca5d4* spawner;  // 0x230
    u8 pad_0x238[0x5d8 - 0x238];
    bool done;  // 0x5d8
    u8 pad_0x5d9[7];
    UnkBallDef_l6ca5d4* def;  // 0x5e0
};

static inline f32 RandomIn(f32 low, f32 high) {
    f32 t = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
    return low + (high - low) * t;
}

// Sets the shock wave's effect and returns the damage that goes with it.
static inline f32 SetEffect(UnkPoolWaveDesc_l6ca5d4* desc) {
    desc->Effect() = g_unk_7172708910;
    return reinterpret_cast<const UnkAttackTunables_l6ca5d4&>(g_tunable_char_class_attack_component).ball_damage;
}

// The collection when it holds polygons.
static inline UnkCollection_l6ca5d4* AsPolygons(UnkCollection_l6ca5d4* collection) {
    s32 type = collection->GetType();
    return collection && type == 16 ? collection : nullptr;
}

void fn_71006ca5d4(UnkSpittailMagmaBallMovement* ball, void* hit_info) {
    auto* self = reinterpret_cast<UnkSpittailBall_l6ca5d4*>(ball);
    auto* hit = static_cast<UnkBallHit_l6ca5d4*>(hit_info);
    f32 size = RandomIn(self->def->min_size, self->def->max_size);
    UnkPoolWaveDesc_l6ca5d4 desc;
    AssignRef(&desc.owner, GetWeakHandle(self->owner));
    desc.Name() = reinterpret_cast<const UnkIdTableView_l6ca5d4&>(GameManagerIdTable()).shockwave_pool;
    desc.position = hit->point;
    desc.field_0x118 = false;
    desc.size = size;
    desc.field_0x12c = 2.0f;
    desc.field_0x120 = self->def->field_0x13c;
    desc.field_0x128 = self->def->field_0x140;
    desc.field_0x130 = self->def->field_0x144;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(desc.damage), SetEffect(&desc));
    desc.field_0xbc = 0x10000000;
    desc.field_0x29 = true;
    desc.field_0x204 = true;
    desc.field_0x208 = 1.0f;
    desc.field_0x20c = true;
    desc.Model() = g_unk_7172708918;
    if (UnkCollection_l6ca5d4* polygons = AsPolygons(hit->target->shape->collection)) {
        const auto* polygon = reinterpret_cast<const UnkPolygon2D*>(ResolveHandleToPoolSlot(&polygons->polygons, hit->edge));
        UnkSegment2D edge = EdgeFrom(polygon, hit->edge & 0xffff);
        fn_7100125b44(&desc.edge, &edge);
    }
    desc.tinted = false;
    ReflectedObject* wave = fn_71009f81d8(reinterpret_cast<UnkShockWavePool_l9f81d8*>(&desc),
                                          reinterpret_cast<UnkPoolActor_l9f81d8*>(self->owner));
    if (self->spawner && self->spawner->actor) {
        ReflectedObject* o = self->spawner->actor->ai;
        if (o && fn_710009d50c(o->refl_GetDynamicClass(), fn_71006db2b8())) {
            auto* ai = reinterpret_cast<UnkVulkranAI_l6ca5d4*>(o);
            base::global::CRntVector<UnkHandlePtr_l6ca5d4>& v = ai->waves;
            desc.field_0x224 = fn_7100413fd0(ai->nav_source);
            UnkHandleRef_l6ca5d4 ref(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(wave)));
            u32 n = v.count;
            u32 capacity = v.capacity;
            if (capacity <= n && v.step != 0)
                capacity = v.GrownCapacity(n);
            // A capacity that doesn't grow past the count (no step) hangs, as in the original.
            if ((s32)n >= (s32)capacity)
                for (;;) {
                }
            fn_710031da18(reinterpret_cast<UnkSlotArray<UnkTag_710031da18>*>(&v), capacity);
            WeakHandle** slot = &v.data[v.count].p;
            *slot = nullptr;
            AssignRef(slot, ref.p);
            ++v.count;
        }
    }
    self->done = true;
}
