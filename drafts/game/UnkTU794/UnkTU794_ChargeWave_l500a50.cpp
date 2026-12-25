// UnkTU794 (unit 794): an EMMI charges its freezing wave: once the wait is over it raises the charge and its sound,
// follows the point it aims at, and fires (fn_7100501398) when the charge is full, the target is near enough, no
// earlier wave flies at the player, the screen has no fade, and no water pool lies in the way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/CAbilityGhostAura.h"
#include "game/CActorComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU101.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU365.h"
#include "game/UnkTU53.h"
#include "game/UnkTU794.h"
#include "game/UnkTimelineCalls.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/sound/SoundPathCopyTag.h"
#include "game/sound/UnkSoundDesc.h"
#include "game_s2/UnkChargeComponent.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkUnit794_A3_b70;
struct UnkListenerList_daec80;
UnkListenerList_daec80* fn_7100502868();
struct UnkWaveMovement_b62a3;
bool fn_7100502998(UnkWaveMovement_b62a3* self);
void SetPolygonWindingDirection(UnkPolygon_b61* self, bool flag);

// The charge sound.
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_71726dda90;
// The timeline's id for the charge.
extern const u64 g_unk_7101649d18;

namespace {

// The point an EMMI aims at, in its AI (+0x14b4c).
struct UnkWaveAim_l500a50 {
    f32 time;
    f32 x;
    f32 y;
    u8 pad_0xc[0xe9 - 0xc];
    bool valid;  // 0xe9
};

struct UnkWaveOwner_l500a50 {
    u8 pad_0x0[0x14b4c];
    UnkWaveAim_l500a50 aim;
};

// The target's movement as far as read here.
struct UnkTargetMovement_l500a50 {
    u8 pad_0x0[0x18a4];
    bool field_0x18a4;
    u8 pad_0x18a5[0x18ac - 0x18a5];
    f32 field_0x18ac;
};

// A list of handles on components.
template <class T>
struct UnkHandle_l500a50 {
    u8 pad_0x0[0x10];
    T* target;  // 0x10
};

template <class T>
struct UnkHandles_l500a50 {
    UnkHandle_l500a50<T>** items;
    u32 count;

    UnkHandle_l500a50<T>** begin() { return items; }
    UnkHandle_l500a50<T>** end() { return items + count; }
};

struct UnkPoints_l500a50 {
    Vector3* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    void Free() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

// A polygon: its points, then the cached length, flags and bounds. A copy has its bounds worked out anew.
struct UnkPolygon_l500a50 {
    UnkPoints_l500a50 points;
    f32 field_0x28;
    bool closed;  // 0x2c
    bool dirty;   // 0x2d
    f32 min_x;    // 0x30
    f32 min_y;
    f32 max_x;
    f32 max_y;
    u32 state;  // 0x40

    UnkPolygon_l500a50(const UnkPolygon_l500a50& other) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(&points), reinterpret_cast<const UnkPart0*>(&other.points));
        field_0x28 = other.field_0x28;
        closed = other.closed;
        dirty = true;
        min_x = __FLT_MAX__;
        min_y = __FLT_MAX__;
        max_x = -__FLT_MAX__;
        max_y = -__FLT_MAX__;
        state = other.state;
    }
    ~UnkPolygon_l500a50() { points.Free(); }
};
static_assert(sizeof(UnkPolygon_l500a50) == 0x48, "UnkPolygon_l500a50 layout");

// A collider's shape; the polygon collections (type 0x10) keep their polygons in a pool.
struct UnkPoolShape_l500a50 {
    void** vtable;
    u8 pad_0x8[0xa0];
    u8 polygons[8];     // 0xa8
    u32 polygon_count;  // 0xb0

    s32 Type() { return reinterpret_cast<s32 (*)(UnkPoolShape_l500a50*)>(vtable[0x18 / 8])(this); }
    UnkPolygon_l500a50* Polygon(u32 handle) {
        return reinterpret_cast<UnkPolygon_l500a50*>(
            ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(polygons), handle));
    }
};

struct UnkPoolCollider_l500a50 {
    u8 pad_0x0[0x158];
    UnkPoolShape_l500a50* shape;  // 0x158
};

// A water pool component.
struct UnkWaterPool_l500a50 {
    u8 pad_0x0[0x18];
    void* field_0x18;
    u8 pad_0x20[0x68];
    UnkPoolCollider_l500a50* collider;  // 0x88
};

// A shape made of polygons.
struct UnkPolygonCollection_l500a50 {
    u8 storage[0x120];

    UnkPolygonCollection_l500a50() { fn_7100d62b04(this); }
    ~UnkPolygonCollection_l500a50() { fn_7100d62bd8(this); }
    void Add(UnkPolygon_l500a50* polygon) {
        fn_7100d62e04(reinterpret_cast<UnkTileOutlines*>(this), reinterpret_cast<UnkTileOutline*>(polygon));
    }
};

// The contact a shape test reports.
struct UnkContact_l500a50 {
    void** vtable;
    s32 field_0x8;
    f32 point[3];  // 0xc
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;

    UnkContact_l500a50()
        : vtable(g_unk_7101a22c60 + 2), field_0x8(-1), point{}, field_0x18(0), field_0x1c(0), field_0x20(0),
          field_0x24(0), field_0x28(0), field_0x2c(0), field_0x30(0), field_0x34(0) {}
};

// A step along the plane, copied member by member.
struct UnkStep_l500a50 {
    f32 x, y;

    explicit UnkStep_l500a50(const CVector3D& v) {
        fn_710007b430(reinterpret_cast<CVector2D*>(this), &v);
    }
    UnkStep_l500a50(const UnkStep_l500a50& other) : x(other.x), y(other.y) {}
};

}  // namespace

static inline const UnkWaveTunables& Tunables() {
    return reinterpret_cast<const UnkWaveTunables&>(g_tunable_emmy_ai_component);
}

static inline bool NearlyEqual(f32 a, f32 b, f32 margin) {
    return a - margin <= b && a + margin >= b;
}

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* tester = g_unk_71726a47a0;
    if (!tester) {
        tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return tester;
}

// Whether `shape` meets the collection `polygons` when it moves by `step`.
static inline UnkColliderResult Sweep(UnkShapeTester_A5_b68* tester, UnkLavaDropsShape_A2_b71& shape,
                                      UnkPolygonCollection_l500a50& polygons, base::math::Matrix44& transform,
                                      UnkStep_l500a50 step, UnkContact_l500a50* contact) {
    return fn_7100d541c0(tester, reinterpret_cast<UnkShape*>(&shape), shape.body,
                         reinterpret_cast<UnkShape*>(&polygons), &transform, &step, contact, false);
}

// Moves a point to the EMMI's eye where its model has one (as EyePosition).
static inline void MoveToEye(const UnkActor* actor, Vector3& point) {
    base::math::Matrix44 node = {};
    node.m[15] = 1.0f;
    node.m[10] = 1.0f;
    node.m[5] = 1.0f;
    node.m[0] = 1.0f;
    if (fn_71011735e8(static_cast<UnkEntity*>(actor->field_0x228), &g_unk_7101649d20, &node, 0)) {
        const Vector3 place(node.m[3], node.m[7], node.m[11]);
        const Vector3 ahead(node.m[0] * 50.0f, node.m[4] * 50.0f, node.m[8] * 50.0f);
        point = Vector3(place.x + ahead.x, place.y + ahead.y, place.z + ahead.z);
    }
}

// The charge sound rises with the charge; it is started where it does not play yet.
static inline void PlayCharge(UnkWaveShooter* self, f32 pitch) {
    base::snd::SoundSlot* slot = self->sound.ref;
    if (slot && slot->serial == self->sound.serial && self->sound.serial != -1 && slot->object) {
        fn_7100105da8(reinterpret_cast<UnkInterp_7100105d34*>(slot->object), pitch, 0.2f);
        return;
    }
    UnkInlineSoundDesc desc(base::global::UnkCopyByPointer{});
    desc.kind.field_0x0 = 6;
    desc.field_0x6d = true;
    desc.field_0x3c = Tunables().field_0xb0;
    desc.field_0x40 = Tunables().field_0xb4;
    desc.field_0x44 = pitch;
    desc.field_0x6c = true;
    desc.path = g_unk_71726dda90;
    self->sound = fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->actor), &desc, &g_empty_str_id, false,
                                true, true);
}

// CLEANUP(steering): tag: the sound description's default path is copied by its pointer (as in fn_7100552af0)
void fn_7100500a50(UnkUnit794_A3_b70* unit, f32 dt) {
    auto* self = reinterpret_cast<UnkWaveShooter*>(unit);
    self->wait += dt;
    if (!(self->wait >= Tunables().field_0x84))
        return;
    if (NearlyEqual(self->charge, 0.0f, 0.001f)) {
        auto* timeline = static_cast<UnkTimelineComponent*>(self->actor->field_0x2e8);
        const base::global::timeline::TLayers layers = base::global::timeline::AllLayers();
        fn_7100a2cb7c(timeline, &g_unk_7101649d18, &layers.bits, false, -1.0f);
    }
    self->charge += dt;
    const f32 full = Tunables().field_0x88;
    const f32 share = (full < self->charge ? full : self->charge) / full;
    PlayCharge(self, 1.0f + fn_7100076020(share, "2") * 2.0f);

    const UnkWaveAim_l500a50& aim = reinterpret_cast<UnkWaveOwner_l500a50*>(self->owner)->aim;
    if (!aim.valid)
        self->field_0x20 = aim.time;
    if (!NearlyEqual(self->field_0x20, aim.time, 0.00001f)) {
        self->field_0x24 = true;
        self->target.x = aim.x;
        self->target.y = aim.y;
        self->target.z = 0.0f;
        self->field_0x34 = aim.time;
    }
    if (!self->field_0x24 || !aim.valid || !(self->charge >= Tunables().field_0x88))
        return;

    if (UnkActor* target = fn_7100d7c990(self->actor)) {
        if (auto* movement = reinterpret_cast<UnkTargetMovement_l500a50*>(target->field_0x200)) {
            if (movement->field_0x18a4)
                return;
            const bool exposed = movement->field_0x18ac >= Tunables().field_0x94;
            const f32 reach = Tunables().field_0x90;
            if (exposed && reach >= 0.0f) {
                const UnkActor* actor = self->actor;
                const CVector3D place = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
                if (LengthSq(place - reinterpret_cast<const CVector3D&>(self->target)) > reach * reach)
                    return;
            } else if (!exposed) {
                return;
            }
            u32 clear = 1;  // bit 0: no wave in flight has the player ahead of it
            for (auto* wave : *reinterpret_cast<UnkHandles_l500a50<UnkWaveMovement_b62a3>*>(fn_7100502868())) {
                const bool ahead = fn_7100502998(wave ? wave->target : nullptr);
                if (ahead)
                    clear = 0;
                if (ahead)
                    break;
            }
            if (!(clear & 1))
                return;
        }
    }
    if (fn_7101053a98(g_unk_7101d47310->field_0x1040) || fn_7101053a0c(g_unk_7101d47310->field_0x1040))
        return;

    // No water pool may lie between the eye and the point aimed at.
    bool clear = true;
    for (auto* handle : *reinterpret_cast<UnkHandles_l500a50<UnkWaterPool_l500a50>*>(fn_71009088a0())) {
        if (!handle)
            continue;
        UnkWaterPool_l500a50* pool = handle->target;
        if (!pool || !fn_710024fbc8(pool) || !pool->field_0x18)
            continue;
        UnkContact_l500a50 contact;
        const Vector3 target(self->target);
        const UnkActor* actor = self->actor;
        Vector3 eye(actor->field_0x44, actor->field_0x54, actor->field_0x64);
        MoveToEye(actor, eye);
        eye.z = 0.0f;
        const UnkStep_l500a50 step(CVector3D{target.x - eye.x, target.y - eye.y, target.z - eye.z});
        UnkLavaDropsShape_A2_b71 wave(&eye, 70.0f);
        UnkPolygonCollection_l500a50 water;
        UnkPoolShape_l500a50* shape = pool->collider->shape;
        if (shape && shape->Type() == 0x10) {
            for (u32 i = 0; i < shape->polygon_count; ++i) {
                if (const UnkPolygon_l500a50* polygon = shape->Polygon(i)) {
                    UnkPolygon_l500a50 outline(*polygon);
                    SetPolygonWindingDirection(reinterpret_cast<UnkPolygon_b61*>(&outline), true);
                    water.Add(&outline);
                }
            }
        }
        UnkShapeTester_A5_b68* tester = Tester();
        base::math::Matrix44 transform = fn_7100d36a2c(reinterpret_cast<UnkShape*>(pool->collider));
        const UnkColliderResult hit = Sweep(tester, wave, water, transform, step, &contact);
        clear &= !(hit.bits & 1);
        if (hit.bits & 1)
            return;
    }
    if (clear)
        fn_7100501398(self);
}
