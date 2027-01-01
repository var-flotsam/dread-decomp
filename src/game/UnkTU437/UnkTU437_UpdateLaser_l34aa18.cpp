// build-flags: debug-info
// UnkTU437 (the CAimComponent unit): updates the aim laser. Decides whether it shows, casts it from the gun to
// what it hits, locks on to the target or the grapple point there, sets the laser's place, length and colours,
// and collects what the sweep since the last frame passes over.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/CountedRef.h"
#include "base/RefCounted.h"
#include "base/UnkCountedArray.h"
#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CName.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityLayout.h"
#include "game/CAbilityMultiLockon.h"
#include "game/CAnimationComponent.h"
#include "game/CFXComponent.h"
#include "game/CGrappleBeamGun.h"
#include "game/CGunComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkTU133.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU218.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/UnkTU432.h"
#include "game/UnkTU437.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTilePoint.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game/sound/UnkSoundDesc.h"
#include "reflected/CAimComponent/CTunableAim.h"
#include "reflected/CCharClassAIGrapplePointComponent.h"
#include "reflected/CCharClassIgnoreAimLaserTrack.h"
#include "reflected/CCharClassIgnoreLaserFXTrack.h"
#include "reflected/CGrappleBeamGun.h"
#include "reflected/CGrappleBeamGun/CTunableGrappleBeamGun.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

extern void* g_unk_7101a23e48[];
extern u64 g_unk_71016490f0;


struct UnkPlayer;
struct UnkMultiLockon_l304c84;
struct UnkAim_7100343ca8;
struct UnkLaserAim;
struct UnkAimLightSelf_l34e22c;
struct UnkAimTarget_ovb0198f;
struct UnkGun_ovb0091;
struct CGrappleBeamComponent;
struct UnkGrappleVisitor;
struct UnkGrappleBeam_b50;
struct UnkGrappleTransform_ovb0047;
struct UnkGrappleVec3_ovb0047;
struct UnkAIGrapplePoint_b45a2;
struct UnkEntityWithSound;
struct UnkVec3_71003e6530;

bool fn_710031c798(UnkMultiLockon_l304c84* self);
void fn_710034dc8c(UnkLaserAim* self);
void fn_710034e22c(UnkAimLightSelf_l34e22c* self);
bool fn_710033fe10(UnkAimTarget_ovb0198f* target);
void* fn_71008407f4(void* gun);
void fn_710083cd54(UnkGun_ovb0091* self, const CStrId* id, s32 value, bool now);
void CGunComponent_CancelPendingIdOrPopQueuedId(UnkGun_ovb0091* self, const CStrId& id);
void* fn_710031ccb0(void* entity);
bool fn_71008ca960(void* life);
void fn_710081c124(CGrappleBeamComponent* self, void* arg, UnkGrappleVisitor* visitor);
bool fn_710081c3b0(UnkGrappleBeam_b50* self, const UnkGrappleTransform_ovb0047* origin,
                   const UnkGrappleVec3_ovb0047* target);
void* fn_710034de30(void* entity);
bool CAIGrapplePointComponent_IsGrappleColliderEnabled(UnkAIGrapplePoint_b45a2* self);

template <class T>
struct UnkLaserRef_l34aa18 {
    T* ptr;

    UnkLaserRef_l34aa18() : ptr(nullptr) {}
    explicit UnkLaserRef_l34aa18(base::RefCounted* p) : ptr(nullptr) { Set(static_cast<T*>(p)); }
    UnkLaserRef_l34aa18(const UnkLaserRef_l34aa18& other) : ptr(nullptr) { Set(other.ptr); }
    ~UnkLaserRef_l34aa18() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    void Set(T* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (T* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
    void Reset() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
            ptr = nullptr;
        }
    }
};

struct UnkLaserCollider_l34aa18;
struct UnkLaserEntity_l34aa18;

struct UnkLaserColliderHandle_l34aa18 : base::RefCounted {
    UnkLaserCollider_l34aa18* target;  // 0x10
};

struct UnkLaserEntityHandle_l34aa18 : base::RefCounted {
    UnkLaserEntity_l34aa18* target;  // 0x10
};
using UnkLaserEntityRef_l34aa18 = UnkLaserRef_l34aa18<UnkLaserEntityHandle_l34aa18>;

// A collision hit (game/CollisionHit.h) that owns its references.
struct UnkLaserHit_l34aa18 {
    UnkLaserRef_l34aa18<UnkLaserColliderHandle_l34aa18> object;
    UnkLaserRef_l34aa18<base::RefCounted> field_0x8;
    s32 id;
    Vector3 point;  // 0x14
    Vector3 field_0x20;
    Vector3 normal;
    f32 fraction;  // 0x38: how far along the segment the hit is
    u32 flags;
    u32 field_0x40;

    UnkLaserHit_l34aa18()
        : id(-1),
          point(0.0f, 0.0f, 0.0f),
          field_0x20(0.0f, 0.0f, 0.0f),
          normal(0.0f, 0.0f, 0.0f),
          fraction(0.0f),
          flags(0),
          field_0x40(0) {}
};
static_assert(sizeof(UnkLaserHit_l34aa18) == 0x48, "hit layout");

struct UnkLaserLife_l34aa18 : ReflectedObject {
    u8 pad_0x8[0x68];
    s32 state;  // 0x70

    void** VTable() { return *reinterpret_cast<void***>(this); }
    // Whether it can be hurt on `collider`.
    bool Accepts(UnkLaserCollider_l34aa18* collider) {
        return reinterpret_cast<bool (*)(UnkLaserLife_l34aa18*, void*)>(VTable()[0x178 / 8])(this, collider);
    }
};

struct UnkLaserAI_l34aa18 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* definition;  // 0x10

    void** VTable() { return *reinterpret_cast<void***>(this); }
    // How it answers the damage request; 0 when it takes it.
    s32 Answer(void* request) {
        return reinterpret_cast<s32 (*)(UnkLaserAI_l34aa18*, void*)>(VTable()[0x250 / 8])(this, request);
    }
    bool IsSolid(const UnkLaserHit_l34aa18* hit) {
        return reinterpret_cast<bool (*)(UnkLaserAI_l34aa18*, const void*)>(VTable()[0x6c0 / 8])(this, hit);
    }
};

struct UnkLaserEntity_l34aa18 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1b8 - 0x94];
    UnkLaserLife_l34aa18* life;  // 0x1b8
    u8 pad_0x1c0[0x228 - 0x1c0];
    void* model;  // 0x228
    void* field_0x230;
    u8 pad_0x238[0x8];
    UnkLaserAI_l34aa18* ai;  // 0x240
    u8 pad_0x248[0x2a0 - 0x248];
    UnkCollisionContainer* collision;  // 0x2a0
};
static_assert(__builtin_offsetof(UnkLaserEntity_l34aa18, collision) == 0x2a0, "layout");

struct UnkLaserBody_l34aa18 : ReflectedObject {
    u8 pad_0x8[0x28];
    UnkLaserEntity_l34aa18* entity;  // 0x30
};

struct UnkLaserCollider_l34aa18 {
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
    virtual u32 GetFlags();  // 0x58
    u8 pad_0x8[0x8];
    UnkLaserBody_l34aa18* body;  // 0x10
};

using UnkLaserIgnored_l34aa18 = base::UnkCountedArray<const CClass*, 32>;

// What a query starts from and what it leaves out.
struct UnkLaserQueryFrom_l34aa18 {
    Vector3 origin;
    const void* filter;
    const UnkLaserIgnored_l34aa18* ignored;

    UnkLaserQueryFrom_l34aa18() {}
    UnkLaserQueryFrom_l34aa18(Vector3 origin_, const void* filter_, const UnkLaserIgnored_l34aa18* ignored_)
        : origin(origin_), filter(filter_), ignored(ignored_) {}
};

// The callback object of a segment query: the closest hit.
struct UnkLaserQueryBase_l34aa18 {
    void** vtable;
    UnkLaserHit_l34aa18 hit;
    bool found;  // 0x50

    UnkLaserQueryBase_l34aa18() {}
    ~UnkLaserQueryBase_l34aa18() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkLaserQuery_l34aa18 : UnkLaserQueryBase_l34aa18 {
    struct From {
        Vector3 origin;
        const UnkLaserIgnored_l34aa18* ignored;

        From() {}
        From(Vector3 origin_, const UnkLaserIgnored_l34aa18* ignored_) : origin(origin_), ignored(ignored_) {}
    };
    From from;  // 0x58

    explicit UnkLaserQuery_l34aa18(Vector3 origin) {
        vtable = g_unk_7101a20fa8 + 2;
        found = false;
        from = From(origin, nullptr);
    }
};
static_assert(__builtin_offsetof(UnkLaserQuery_l34aa18, from) == 0x58, "query layout");

// The same, leaving out what the aim's filter and the ignored classes name.
struct UnkLaserFilteredQuery_l34aa18 : UnkLaserQueryBase_l34aa18 {
    UnkLaserQueryFrom_l34aa18 from;  // 0x58
    bool field_0x78;
    UnkLaserQueryFrom_l34aa18 filter_from;  // 0x80

    UnkLaserFilteredQuery_l34aa18(Vector3 origin, const void* filter, const UnkLaserIgnored_l34aa18* ignored) {
        found = false;
        from = UnkLaserQueryFrom_l34aa18(origin, filter, ignored);
        vtable = g_unk_7101a23e48 + 2;
        field_0x78 = false;
        filter_from = UnkLaserQueryFrom_l34aa18(origin, filter, ignored);
    }
};

// A point's place in the plane.
static inline CVector2D Flat(const Vector3& v) { return CVector2D{v.x, v.y}; }

// Everything a shape overlaps.
struct UnkLaserOverlaps_l34aa18 {
    void** vtable;
    base::UnkCountedArray<UnkLaserHit_l34aa18, 128> hits;  // 0x8

    UnkLaserOverlaps_l34aa18() {
        vtable = g_unk_7101a23c80 + 2;
        hits.count = 0;
    }
    ~UnkLaserOverlaps_l34aa18() {
        vtable = g_unk_7101a23c80 + 2;
        for (u64 i = 0; i < hits.count; i++)
            hits.begin()[i].~UnkLaserHit_l34aa18();
    }
};

// The damage a shot along the laser would ask for (game/DamageRequest.h).
struct UnkLaserRequest_l34aa18 {
    u8 pad_0x0[0x60];
    UnkLaserCollider_l34aa18* collider;  // 0x60
    u8 pad_0x68[0xb4 - 0x68];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x100 - 0xb8];

    UnkLaserRequest_l34aa18() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkLaserRequest_l34aa18() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkLaserRequest_l34aa18) == 0x100, "request layout");

struct UnkLaserPolygon_l34aa18 {
    u8 pad_0x0[0x98];
    bool field_0x98;
    u8 pad_0x99[0x120 - 0x99];

    UnkLaserPolygon_l34aa18() { fn_7100d62b04(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(this)); }
    ~UnkLaserPolygon_l34aa18() { fn_7100d62bd8(this); }
};

struct UnkLaserMoveState_l34aa18 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
    u8 pad_0x14[0x1c4 - 0x14];
    f32 time;  // 0x1c4
};

struct UnkLaserMovement_l34aa18 {
    void** vtable;
    u8 pad_0x8[0x2d08 - 0x8];
    UnkLaserMoveState_l34aa18* current;  // 0x2d08
    u8 pad_0x2d10[0x8];
    base::UnkCountedArray<UnkLaserMoveState_l34aa18*, 32> states;  // 0x2d18

    bool IsBusy() { return reinterpret_cast<bool (*)(UnkLaserMovement_l34aa18*)>(vtable[0x3b8 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkLaserMovement_l34aa18, states) == 0x2d18, "layout");

struct UnkLaserInput_l34aa18 {
    u8 pad_0x0[0x9e6];
    u8 buttons;  // 0x9e6
};

struct UnkLaserGun_l34aa18 {
    u8 pad_0x0[0x178];
    bool busy;  // 0x178
};

struct UnkLaserFx_l34aa18;

struct UnkLaserOwner_l34aa18 {
    u8 pad_0x0[0x1d8];
    UnkLaserInput_l34aa18* input;  // 0x1d8
    u8 pad_0x1e0[0x28];
    UnkLaserMovement_l34aa18* movement;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
    UnkEntity* entity;                 // 0x228
    u8 pad_0x230[0x50];
    UnkLaserFx_l34aa18* fx;  // 0x280
    u8 pad_0x288[0x20];
    UnkLaserGun_l34aa18* gun;  // 0x2a8
};
static_assert(__builtin_offsetof(UnkLaserOwner_l34aa18, gun) == 0x2a8, "layout");

// An object with a slot that answers whether it is ready.
struct UnkLaserShot_l34aa18 {
    void** vtable;
    bool IsReady() { return reinterpret_cast<bool (*)(UnkLaserShot_l34aa18*)>(vtable[0x68 / 8])(this); }
};

struct UnkLaserPart_l34aa18 {
    void** vtable;
    u8 pad_0x8[0x3];
    u8 kind;  // 0xb

    void SetColor(u32 index, const base::color::CColor4F& color, bool now) {
        reinterpret_cast<void (*)(UnkLaserPart_l34aa18*, u32, const base::color::CColor4F&, bool)>(vtable[0xe0 / 8])(
            this, index, color, now);
    }
};

struct UnkLaserMaterials_l34aa18 {
    u8 pad_0x0[0x78];
    void* field_0x78;
};

struct UnkLaserModel_l34aa18 {
    void** vtable;
    u8 pad_0x8[0x158];
    UnkLaserMaterials_l34aa18* materials;  // 0x160

    bool IsEnabled() { return reinterpret_cast<bool (*)(UnkLaserModel_l34aa18*)>(vtable[0x58 / 8])(this); }
    // Shows or hides the part the name is for.
    void ShowPart(const base::global::CName& name, bool on) { fn_7100199420(materials->field_0x78, &name.hash, on); }
    void SetScale(const Vector3& scale) {
        reinterpret_cast<void (*)(UnkLaserModel_l34aa18*, const Vector3&)>(vtable[0x20 / 8])(this, scale);
    }
    void SetColor(u32 index, const base::color::CColor4F& color, bool now) {
        reinterpret_cast<void (*)(UnkLaserModel_l34aa18*, u32, const base::color::CColor4F&, bool)>(vtable[0xe0 / 8])(
            this, index, color, now);
    }
};

struct UnkLaserState_l34aa18 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

// The array of the references to what the sweep passed (base::global::CRntVector's layout).
struct UnkLaserRefs_l34aa18 {
    UnkLaserEntityRef_l34aa18* data;
    u32 count;
    u32 capacity;
    u32 step;
    u8 pad_0x14[0x14];

    void Clear() {
        for (u64 i = 0; i < count; ++i)
            data[i].~UnkLaserEntityRef_l34aa18();
        count = 0;
    }
    void PushBack(const UnkLaserEntityRef_l34aa18& value) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        fn_710031da18(reinterpret_cast<UnkSlotArray<UnkTag_710031da18>*>(this), new_capacity);
        new (&data[count]) UnkLaserEntityRef_l34aa18(value);
        ++count;
    }
};

// The aim frame (fn_7100347bd8 and fn_7100347fe0 fill it).
struct UnkLaserFrame_l34aa18 {
    f32 angle;
    f32 target_angle;
    f32 field_0x8;
    Vector3 field_0xc;
    Vector3 direction;
    Vector3 point;
    Vector3 center;
    CStrId name;                       // 0x40: the target's collider
    UnkLaserEntityRef_l34aa18 target;  // 0x48
    Vector3 origin;                    // 0x50
    Vector3 corners[6];
};
static_assert(sizeof(UnkLaserFrame_l34aa18) == 0xa8, "frame layout");

struct UnkLaserSelf_l34aa18 {
    u8 pad_0x0[0x30];
    UnkLaserOwner_l34aa18* owner;  // 0x30
    u8 pad_0x38[0x18];
    UnkLaserState_l34aa18* state;  // 0x50
    u8 pad_0x58[0x2d8 - 0x58];
    f32 delay;  // 0x2d8
    u8 pad_0x2dc[0x4f0 - 0x2dc];
    UnkLaserModel_l34aa18* laser;  // 0x4f0
    Vector3 from;                  // 0x4f8
    Vector3 to;                    // 0x504
    Vector3 last_from;             // 0x510
    Vector3 last_to;               // 0x51c
    u8 pad_0x528[0x580 - 0x528];
    UnkLaserFrame_l34aa18 frame;       // 0x580
    u32 misses;                        // 0x628
    bool locked;                       // 0x62c
    UnkLaserEntityRef_l34aa18 target;  // 0x630
    u8 pad_0x638[0x8];
    bool collecting;              // 0x640
    bool collecting_ready;        // 0x641
    UnkLaserRefs_l34aa18 passed;  // 0x648
    u8 pad_0x670[0x8];
    bool grappling;  // 0x678
    f32 field_0x67c;
    UnkLaserEntityHandle_l34aa18* melee_target;  // 0x680
    u8 pad_0x688[0xa];
    bool field_0x692;
    f32 locked_time;  // 0x694
    f32 sound_time;   // 0x698
    u8 pad_0x69c[0x7];
    bool own_colors;                        // 0x6a3
    base::color::CColor4F inner_colors[2];  // 0x6a4
    base::color::CColor4F outer_colors[2];  // 0x6c4
    u8 pad_0x6e4[0x848 - 0x6e4];
    u8 filter[0x104];                   // 0x848
    u32 weapon_flags;                   // 0x94c
    void* light;                        // 0x950
    base::color::CColor4F light_color;  // 0x958
    u8 pad_0x968[0x8];
    UnkLaserEntityHandle_l34aa18* aim_at;  // 0x970
    s64 aim_at_bone;                       // 0x978
    f32 moving_time;                       // 0x980
};
static_assert(__builtin_offsetof(UnkLaserSelf_l34aa18, misses) == 0x628, "layout");
static_assert(__builtin_offsetof(UnkLaserSelf_l34aa18, grappling) == 0x678, "layout");
static_assert(__builtin_offsetof(UnkLaserSelf_l34aa18, own_colors) == 0x6a3, "layout");
static_assert(__builtin_offsetof(UnkLaserSelf_l34aa18, inner_colors) == 0x6a4, "layout");
static_assert(__builtin_offsetof(UnkLaserSelf_l34aa18, weapon_flags) == 0x94c, "layout");
static_assert(__builtin_offsetof(UnkLaserSelf_l34aa18, moving_time) == 0x980, "layout");

struct UnkLaserGrappleGun_l34aa18 {
    void** vtable;
    u8 pad_0x8[0x1869];
    bool charged;  // 0x1871
    u8 pad_0x1872;
    bool field_0x1873;
    u8 pad_0x1874[0x14];
    UnkLaserEntityHandle_l34aa18* beam_component;  // 0x1888

    bool IsUsable() { return reinterpret_cast<bool (*)(UnkLaserGrappleGun_l34aa18*)>(vtable[0x30 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkLaserGrappleGun_l34aa18, beam_component) == 0x1888, "layout");

struct UnkLaserLockon_l34aa18 : CAbility {
    u8 pad_0x390[0x728 - 0x390];
    f32 field_0x728;
};
static_assert(__builtin_offsetof(UnkLaserLockon_l34aa18, field_0x728) == 0x728, "layout");

struct UnkAIDefinition_l34aa18 : ReflectedObject {
    u8 pad_0x8[0x148];
    void* grapple_name;  // 0x150
};
struct UnkGrapplePointDefinition_l34aa18 : ReflectedObject {
    u8 pad_0x8[0x70];
    void* name;  // 0x78
};
struct UnkGrapplePoint_l34aa18 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* definition;  // 0x10
};

// Statics of this TU that aren't reconstructed: padding that puts the two sounds at their original offsets.
namespace {
alignas(8) char unk_statics_0[0x60];
char unk_statics_anchor;
}  // namespace

// CLEANUP(steering): padding: the unit's unwritten 96 bytes of statics between the guards and the sounds
void refl_UnkStaticsUse_710034aa18(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

static inline f32 NonNegative(f32 value) {
    return value <= 0.0f ? 0.0f : value;
}

// A colour whose components are clamped to be non-negative.
struct UnkLaserColor_l34aa18 : base::color::CColor4F {
    UnkLaserColor_l34aa18(const CVector3D& rgb, f32 alpha) {
        r = NonNegative(rgb.x);
        g = NonNegative(rgb.y);
        b = NonNegative(rgb.z);
        a = NonNegative(alpha);
    }
};

static inline base::color::CColor4F WithAlpha(const CVector3D& rgb, f32 alpha) {
    return base::color::CColor4F(rgb.x, rgb.y, rgb.z, alpha);
}

static inline base::color::CColor4F Clamped(const base::color::CColor4F& other) {
    base::color::CColor4F color;
    color.r = NonNegative(other.r);
    color.g = NonNegative(other.g);
    color.b = NonNegative(other.b);
    color.a = NonNegative(other.a);
    return color;
}
constexpr u64 kLaserPart_l34aa18 = 0x020ebe20de0b0081;

static inline const CGrappleBeamGun::CTunableGrappleBeamGun& GrappleTunable() {
    return reinterpret_cast<const CGrappleBeamGun::CTunableGrappleBeamGun&>(g_tunable_grapple_beam_gun);
}
static inline bool IsWithin(f32 value, f32 low, f32 high) {
    return !(value < low) && !(value > high);
}

// Whether two values differ by no more than `tolerance`.
static inline bool Near(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

static inline const CStrId& WaitingName_l34aa18() {
    return *reinterpret_cast<const CStrId*>(reinterpret_cast<const char*>(&GameManagerIdTable()) + 0x20a0);
}

static inline ReflectedObject* AsClass(ReflectedObject* object, const CClass* (*cls)()) {
    return fn_710009d50c(object->refl_GetDynamicClass(), cls()) ? object : nullptr;
}

static inline bool IsCollisionBody(UnkLaserBody_l34aa18* body) {
    return fn_710009d50c(body->refl_GetDynamicClass(), fn_710085fc44());
}
static inline UnkLaserBody_l34aa18* AsCollisionBody(UnkLaserBody_l34aa18* body) {
    return IsCollisionBody(body) ? body : nullptr;
}

static inline UnkLaserCollider_l34aa18* ColliderOf(const UnkLaserHit_l34aa18& hit) {
    return hit.object.ptr ? hit.object.ptr->target : nullptr;
}

static inline bool PlaysName(UnkAnimationComponent* animation, const CStrId& name) {
    return CAnimationComponent_IsPlayingActionNameContaining(
        reinterpret_cast<UnkStruct_710117af10*>(animation),
        reinterpret_cast<UnkCls_710117af10**>(const_cast<CStrId*>(&name)), false);
}

static inline UnkLaserShot_l34aa18* CurrentShot(UnkLaserSelf_l34aa18* self) {
    return reinterpret_cast<UnkLaserShot_l34aa18*>(
        fn_710083cd4c(reinterpret_cast<UnkSamusGunComponent_b50*>(self->owner->gun)));
}
static inline UnkLaserShot_l34aa18* CurrentMissile(UnkLaserSelf_l34aa18* self) {
    return static_cast<UnkLaserShot_l34aa18*>(fn_71008407f4(self->owner->gun));
}

static inline bool IsInState(const UnkLaserSelf_l34aa18* self, s32 kind) {
    return self->state && self->state->kind == kind;
}

struct UnkLaserTrack_l34aa18 {
    u8 pad_0x0[0x18];
    bool while_locking;  // 0x18: the lock-on is not ignored
};
static inline const UnkLaserTrack_l34aa18* TrackOf(const UnkTrackQuery& query) {
    return reinterpret_cast<const UnkLaserTrack_l34aa18*>(query.result);
}

static inline bool IsSame(const UnkLaserMoveState_l34aa18* current, const UnkLaserMoveState_l34aa18* state) {
    return state && current == state;
}
static inline bool IsReady(UnkLaserSelf_l34aa18* self) {
    if (IsInState(self, 2) && self->field_0x67c < 0.12f && self->owner->movement)
        return !fn_71009e6434(reinterpret_cast<UnkHelper*>(self->owner->movement));
    return true;
}

static inline void RestartLaser(UnkLaserSelf_l34aa18* self) {
    fn_710034dc8c(reinterpret_cast<UnkLaserAim*>(self));
    self->last_from = self->from;
    self->last_to = self->to;
}

static inline UnkCameraCtrl* AsAutofocus(UnkCameraCtrl* camera) {
    if (!camera)
        return nullptr;
    return fn_710009d50c(camera->vf_0x0(), fn_7100720464()) ? camera : nullptr;
}
// Whether the button that arms the grapple beam is up.
static inline bool GrappleButtonUp(UnkLaserSelf_l34aa18* self, u8 mask) {
    return !(self->owner->input->buttons & mask);
}

static inline bool IsGrappleArmed(UnkLaserSelf_l34aa18* self, const UnkLaserGrappleGun_l34aa18* gun) {
    using Mode = CGrappleBeamGun::ESelectionMode;
    using Input = CGrappleBeamGun::ESelectionInput;
    switch (static_cast<Mode>(GrappleTunable().iSelectionMode)) {
        case Mode::AIM_AUTOMATIC_DESELECT_HOLDING_INPUT:
            switch (static_cast<Input>(GrappleTunable().iSelectionInput)) {
                case Input::LS:
                    return GrappleButtonUp(self, 8);
                case Input::ZR:
                    return GrappleButtonUp(self, 4);
                case Input::RS:
                    return GrappleButtonUp(self, 0x10);
                default:
                    return false;
            }
        case Mode::AIM_MANUAL_SELECT_HOLDING_INPUT:
        case Mode::NO_AIM_SELECT_HOLDING_INPUT:
        case Mode::NO_AIM_TOGGLE_PRESSING_INPUT:
            return gun->charged;
        default:
            return true;
    }
}

// Whether the grapple beam can hold what `hit` is on.
static inline bool CanGrapple(CGrappleBeamComponent* beam, UnkLaserHit_l34aa18* hit) {
    ReflectedObject* point = fn_710034dd54(AsCollisionBody(hit->object.ptr->target->body)->entity);
    using VisitFn = bool (*)(CGrappleBeamComponent*, void*, UnkGrappleVisitor*);
    return point && reinterpret_cast<VisitFn>(fn_710081c124)(beam, hit, reinterpret_cast<UnkGrappleVisitor*>(point));
}
static inline bool InGrappleReach(UnkLaserSelf_l34aa18* self, CGrappleBeamComponent* beam,
                                  const UnkLaserHit_l34aa18& hit) {
    return fn_710081c3b0(reinterpret_cast<UnkGrappleBeam_b50*>(beam),
                         reinterpret_cast<const UnkGrappleTransform_ovb0047*>(self->owner),
                         reinterpret_cast<const UnkGrappleVec3_ovb0047*>(&hit.point));
}

// Locks on to `entity` when it is near enough or on the screen.
static inline bool LockOn(UnkLaserSelf_l34aa18* self, UnkLaserEntityRef_l34aa18& target, UnkLaserEntity_l34aa18* entity,
                          const UnkLaserHit_l34aa18& hit, f32 length, f32 back) {
    if (length * hit.fraction - back < 1400.0f || fn_7100d7bea0(reinterpret_cast<UnkActor*>(entity), 1)) {
        self->misses = 0;
        target.Set(
            reinterpret_cast<UnkLaserEntityHandle_l34aa18*>(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(entity))));
        return true;
    }
    return false;
}

// Whether `a` is nearer to `from` than `b` is.
static inline bool IsNearer(const Vector3& from, const Vector3& a, const Vector3& b) {
    const f32 to_b = DistanceSq(from, b);
    return DistanceSq(from, a) < to_b;
}

// Whether the hit of `query` passes CanGrapple and InGrappleReach, or else whether `grapple_query` finds one on the
// segment that does, nearer to `start` than that hit or less than 1 from it; `hit` is then the second.
static inline bool Helper1_l34aa18(UnkLaserSelf_l34aa18* self, CGrappleBeamComponent* beam, UnkTree* tree,
                               const UnkHitSegment2D& segment, const Vector3& start,
                               UnkLaserFilteredQuery_l34aa18& query, UnkLaserQuery_l34aa18& grapple_query,
                               UnkLaserHit_l34aa18*& hit) {
    if (IsCollisionBody(query.hit.object.ptr->target->body) && CanGrapple(beam, &query.hit) &&
        InGrappleReach(self, beam, query.hit))
        return true;
    if (!(fn_7100d5c518(tree, 0x20000, reinterpret_cast<const UnkBox*>(&segment), &grapple_query, 2) &&
          InGrappleReach(self, beam, grapple_query.hit) && CanGrapple(beam, &grapple_query.hit)))
        return false;
    if (DistanceSq(query.hit.point, grapple_query.hit.point) < 1.0f) {
        hit = &grapple_query.hit;
        return true;
    }
    if (IsNearer(start, grapple_query.hit.point, query.hit.point)) {
        hit = &grapple_query.hit;
        return true;
    }
    return false;
}

static inline void AddPoint(UnkTileOutline& outline, const CVector2D& p) {
    UnkTilePoint point = {p.x, p.y, 0.0f};
    fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

static inline UnkLaserEntity_l34aa18* TargetOf(const UnkLaserEntityRef_l34aa18& ref) {
    return ref.ptr ? ref.ptr->target : nullptr;
}

static inline bool Contains(const UnkLaserRefs_l34aa18& refs, const UnkLaserEntityRef_l34aa18& ref) {
    bool found = false;
    for (UnkLaserEntityRef_l34aa18 *p = refs.data, *end = p + refs.count; p != end; ++p) {
        bool same;
        {
            UnkLaserEntityRef_l34aa18 other(*p);
            UnkLaserEntity_l34aa18* wanted = TargetOf(ref);
            same = TargetOf(other) == wanted;
            found |= same;
        }
        if (same)
            return true;
    }
    return found;
}

static inline CVector2D Helper2_l34aa18(CVector2D v, f32 s) {
    return CVector2D{v.x * s, v.y * s};
}

struct UnkLaserPoint_l34aa18 : CVector2D {
    explicit UnkLaserPoint_l34aa18(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
};

static inline void Helper3_l34aa18(UnkLaserModel_l34aa18* laser, const Vector3& at) {
    fn_7100145f28(reinterpret_cast<UnkSwitchObject*>(laser), &at);
}

static inline f32 Sign(f32 value) {
    return (value > 0.0f) - (value < 0.0f);
}

static inline void PlayLockSound(UnkLaserSelf_l34aa18* self, UnkSoundDesc& sound, const CFilePathStrId& path) {
    sound.kind.field_0x0 = 0;
    sound.path = path;
    sound.field_0x38 = 0.3f;
    sound.field_0x3c = 500.0f;
    sound.field_0x6d = true;
    sound.field_0x40 = 2000.0f;
    fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->owner), &sound, &g_empty_str_id, false, true, true);
    self->sound_time = 0.0f;
}

static inline void CheckAccepts(const UnkLaserFrame_l34aa18& frame, bool& accepted) {
    UnkLaserLife_l34aa18* life = frame.target.ptr->target->life;
    UnkCollisionContainer* collision = frame.target.ptr->target->collision;
    if (life && collision)
        accepted = life->Accepts(reinterpret_cast<UnkLaserCollider_l34aa18*>(fn_71008640a4(collision, &frame.name)));
}

void fn_710034aa18(UnkLaserSelf_l34aa18* self, f32 dt) {
    UnkAnimationComponent* animation = self->owner->animation;
    UnkEntity* entity = self->owner->entity;
    Matrix44 muzzle = {};
    muzzle.m[15] = 1.0f;
    muzzle.m[10] = 1.0f;
    muzzle.m[5] = 1.0f;
    muzzle.m[0] = 1.0f;
    {
        u64 key = GameManagerIdTable().field_0xd30.data->Key();
        fn_71011735e8(entity, &key, &muzzle, 0);
    }
    Vector3 position = reinterpret_cast<const Transform&>(muzzle).GetTranslation();
    const Vector3 direction = Normalized(Vector3(muzzle.m[0], muzzle.m[4], 0.0f));

    UnkTrackQuery ignore_aim = {fn_7100d03e08(), nullptr, -1.0f};
    fn_710117b08c(self->owner->animation, &ignore_aim);
    auto* lockon =
        reinterpret_cast<UnkLaserLockon_l34aa18*>(fn_7100df59cc(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)));
    bool locking = lockon && lockon->State() == 6 && !fn_710031c798(reinterpret_cast<UnkMultiLockon_l304c84*>(lockon));

    bool moving = false;
    const bool blocked = animation && fn_710117b348(animation, fn_7100cf0d38());
    bool shown;
    if (locking && blocked && IsInState(self, 1) && TrackOf(ignore_aim))
        shown = TrackOf(ignore_aim)->while_locking;
    else
        shown = !blocked;
    if (shown && CurrentShot(self))
        shown = CurrentShot(self)->IsReady();
    if (shown && CurrentMissile(self))
        shown = CurrentMissile(self)->IsReady();
    if (shown)
        shown = !fn_710117b348(self->owner->animation, CCharClassIgnoreLaserFXTrack::refl_GetClass());
    if (shown && IsInState(self, 3) && self->melee_target && self->melee_target->target)
        shown = self->melee_target->target->life->state != 2;
    if (lockon && shown)
        shown = !IsWithin(lockon->field_0x728, 0.0f, 0.7f);
    if (shown && self->state) {
        shown = self->state->kind != 1;
        if (locking && !shown) {
            // The lock-on lets it show while nothing the player does forbids it.
            if (!TrackOf(ignore_aim) || TrackOf(ignore_aim)->while_locking ||
                fn_710117b348(self->owner->animation, fn_7100cf919c())) {
                static const CStrId s_waiting("waiting", true);
                shown = true;
                if (PlaysName(self->owner->animation, s_waiting)) {
                    shown = false;
                } else if (self->owner->movement) {
                    if (fn_71009e6434(reinterpret_cast<UnkHelper*>(self->owner->movement))) {
                        moving = PlaysName(self->owner->animation, WaitingName_l34aa18());
                        shown = moving;
                    } else if (self->owner->movement && fn_71009e12d0(self->owner->movement) &&
                               !self->owner->movement->IsBusy()) {
                        UnkLaserMovement_l34aa18* movement = self->owner->movement;
                        UnkLaserMoveState_l34aa18* slide = base::FindState(movement->states, 6);
                        if (IsSame(movement->current, slide) && slide->time <= 0.233f)
                            shown = false;
                    }
                }
            }
        }
    }
    if (!moving) {
        if (IsInState(self, 1))
            self->moving_time = 0.0f;
        else
            self->moving_time = 0.12f;
    } else {
        self->moving_time += dt;
        shown = self->moving_time >= 0.12f;
    }

    bool ready = false;
    if (shown) {
        ready = IsReady(self);
        if (self->delay > 0.0f && ready) {
            self->delay -= dt;
            if (self->delay <= 0.0f)
                RestartLaser(self);
        }
    }
    self->sound_time += dt;
    if (ready) {
        const Vector3 reach = position + direction * 3000.0f;
        if (self->delay <= 0.0f && !(self->laser && self->laser->IsEnabled()))
            RestartLaser(self);

        if (self->laser) {
            bool autofocus = false;
            if (CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310))
                autofocus = AsAutofocus(fn_71010e2080(holder)) != nullptr;
            self->laser->ShowPart(base::global::CName("laser_nm"), !autofocus);
            self->laser->ShowPart(base::global::CName("laser_sp"), autofocus);
        }

        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        CVector2D end = Flat(reach);
        Vector3 start;
        f32 back;
        // The laser starts at the first wall behind the muzzle.
        UnkHitSegment2D back_segment(Flat(position), Flat(position - direction * 120.0f));
        UnkLaserQuery_l34aa18 back_query(position);
        if (fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&back_segment), &back_query, 2)) {
            back = Length(back_query.hit.point - position);
            start = back_query.hit.point;
        } else {
            start = position - direction * 120.0f;
            back = 120.0f;
        }
        UnkHitSegment2D segment(Flat(start), end);
        UnkLaserIgnored_l34aa18 ignored;
        ignored.count = 0;
        ignored.begin()[ignored.count] = CCharClassIgnoreAimLaserTrack::refl_GetClass();
        ++ignored.count;
        UnkLaserFilteredQuery_l34aa18 query(start, self->filter, &ignored);
        bool has_hit = fn_7100d5c518(tree, 0x81481, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
        UnkLaserQuery_l34aa18 grapple_query(start);
        self->target.Reset();
        self->passed.Clear();

        UnkLaserHit_l34aa18* hit = nullptr;
        bool solid = false;
        bool grapple = false;
        bool melee_grapple = false;
        bool blocks = true;
        if (has_hit) {
            solid = true;
            if (UnkLaserCollider_l34aa18* collider = ColliderOf(query.hit))
                solid = !(collider->GetFlags() & 0x1000);
            end.x = query.hit.point.x;
            end.y = query.hit.point.y;
            hit = &query.hit;

            UnkLaserGun_l34aa18* gun = self->owner->gun;
            auto* grapple_gun = reinterpret_cast<UnkLaserGrappleGun_l34aa18*>(
                fn_710030c5fc(reinterpret_cast<UnkAuraGunOwner*>(gun), GameManagerIdTable().field_0x1240));
            if (grapple_gun && grapple_gun->IsUsable() && !self->owner->gun->busy) {
                auto* beam = reinterpret_cast<CGrappleBeamComponent*>(
                    grapple_gun->beam_component ? grapple_gun->beam_component->target : nullptr);
                bool armed = IsGrappleArmed(self, grapple_gun);
                bool boss = fn_7100df5b00(g_unk_7101d47310);
                if (armed & !boss) {
                    UnkLaserHit_l34aa18* new_hit = hit;
                    grapple = Helper1_l34aa18(self, beam, tree, segment, start, query, grapple_query, new_hit);
                    hit = new_hit;
                }
                if (g_tunable_aim.bAutoLockOnForceAutoGrapple && IsInState(self, 3)) {
                    if (auto* point = static_cast<UnkGrapplePoint_l34aa18*>(
                            fn_710034de30(self->frame.target.ptr ? self->frame.target.ptr->target : nullptr))) {
                        UnkLaserAI_l34aa18* ai = self->frame.target.ptr->target->ai;
                        bool enabled = CAIGrapplePointComponent_IsGrappleColliderEnabled(
                            reinterpret_cast<UnkAIGrapplePoint_b45a2*>(point));
                        if (ai && enabled) {
                            ReflectedObject* object = ai->definition;
                            auto* definition = static_cast<UnkAIDefinition_l34aa18*>(
                                object ? AsClass(object, fn_7100408b2c) : nullptr);
                            auto* point_definition = static_cast<UnkGrapplePointDefinition_l34aa18*>(
                                AsClass(point->definition, CCharClassAIGrapplePointComponent::refl_GetClass));
                            melee_grapple = definition->grapple_name == point_definition->name;
                            if (melee_grapple)
                                grapple = true;
                        }
                    }
                }
            }

            if (IsCollisionBody(hit->object.ptr->target->body)) {
                UnkLaserEntity_l34aa18* struck = AsCollisionBody(hit->object.ptr->target->body)->entity;
                UnkLaserCollider_l34aa18* collider = ColliderOf(*hit);
                if (collider && (collider->GetFlags() & 0x1080) && struck->ai) {
                    blocks = struck->ai->IsSolid(hit);
                    solid = blocks;
                }
                if (struck->ai && fn_710009d50c(struck->ai->refl_GetDynamicClass(), fn_710053b934()))
                    solid = fn_7100d7bea0(reinterpret_cast<UnkActor*>(struck), 1);
            }
        }

        if (self->grappling != grapple) {
            self->grappling = grapple;
            if (grapple)
                fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_71016490f0, false);
            else
                fn_7100d7c94c(reinterpret_cast<UnkActor*>(self->owner), &g_unk_71016490f0);
            using Mode = CGrappleBeamGun::ESelectionMode;
            using Input = CGrappleBeamGun::ESelectionInput;
            bool switch_gun = melee_grapple;
            switch (static_cast<Mode>(GrappleTunable().iSelectionMode)) {
                case Mode::AIM_AUTOMATIC:
                    switch_gun = true;
                    break;
                case Mode::AIM_AUTOMATIC_DESELECT_HOLDING_INPUT:
                    switch (static_cast<Input>(GrappleTunable().iSelectionInput)) {
                        case Input::LS:
                            switch_gun |= GrappleButtonUp(self, 8);
                            break;
                        case Input::ZR:
                            switch_gun |= GrappleButtonUp(self, 4);
                            break;
                        case Input::RS:
                            switch_gun |= GrappleButtonUp(self, 0x10);
                            break;
                        default:
                            break;
                    }
                    break;
                default:
                    break;
            }
            if (switch_gun) {
                if (self->grappling) {
                    if (melee_grapple) {
                        if (auto* grapple_gun = static_cast<UnkLaserGrappleGun_l34aa18*>(fn_710034df0c(
                                reinterpret_cast<char*>(self->owner->gun), &GameManagerIdTable().field_0x1240)))
                            grapple_gun->field_0x1873 = true;
                    }
                    fn_7100839b00(reinterpret_cast<char*>(self->owner->gun), false);
                    fn_710083cd54(reinterpret_cast<UnkGun_ovb0091*>(self->owner->gun),
                                  &GameManagerIdTable().field_0x1240, 1, false);
                } else {
                    CGunComponent_CancelPendingIdOrPopQueuedId(reinterpret_cast<UnkGun_ovb0091*>(self->owner->gun),
                                                               GameManagerIdTable().field_0x1240);
                }
            }
        }

        UnkLaserFx_l34aa18* fx = nullptr;
        UnkLaserEntity_l34aa18* held = nullptr;
        if (self->laser && self->laser->IsEnabled())
            fx = self->owner->fx;
        if (fx) {
            bool lock = self->grappling;
            bool update = lock || !blocks;
            if (IsInState(self, 3)) {
                lock = Near(self->frame.angle, self->frame.target_angle, 0.3f);
                update = true;
            } else {
                if (solid && ColliderOf(*hit)) {
                    UnkLaserBody_l34aa18* body = ColliderOf(*hit)->body;
                    held = body && IsCollisionBody(body) ? body->entity : nullptr;
                    UnkLaserRequest_l34aa18 request;
                    request.flags = self->weapon_flags;
                    request.collider = ColliderOf(*hit);
                    if (held) {
                        const f32 length = back + 3000.0f;
                        if (held->life) {
                            if (held->life->Accepts(ColliderOf(*hit))) {
                                if ((held->ai && held->ai->Answer(&request) == 0) || held->field_0x230) {
                                    if (LockOn(self, self->target, held, *hit, length, back)) {
                                        lock = true;
                                        update = true;
                                    }
                                    held = nullptr;
                                } else if (!(held->ai && held->ai->Answer(&request) != 0)) {
                                    UnkLaserLife_l34aa18* life = held->life;
                                    if (life && fn_710009d50c(life->refl_GetDynamicClass(), fn_71008c94d4()) &&
                                        fn_71008ca960(life))
                                        if (LockOn(self, self->target, held, *hit, length, back)) {
                                            lock = true;
                                            update = true;
                                        }
                                    held = nullptr;
                                }
                            } else {
                                held = nullptr;
                            }
                        } else {
                            if (fn_710031ccb0(held) && fn_7100df5b00(g_unk_7101d47310) &&
                                fn_710033fe10(reinterpret_cast<UnkAimTarget_ovb0198f*>(ColliderOf(*hit))))
                                if (LockOn(self, self->target, held, *hit, length, back)) {
                                    lock = true;
                                    update = true;
                                }
                            held = nullptr;
                        }
                    }
                }
                if (!lock) {
                    // Every third frame without a target, looks for one near the aim.
                    ++self->misses;
                    if (self->misses % 3 == 0 &&
                        (solid ? blocks & !(Dot(direction, hit->point - position) <= 0.0f) : blocks)) {
                        UnkLaserFrame_l34aa18 frame(self->frame);
                        fn_71003460ec(reinterpret_cast<UnkAimUpdate_b49*>(self), &frame, 0xf, 100.0f);
                        if (frame.target.ptr && frame.target.ptr->target) {
                            bool accepted = true;
                            CheckAccepts(frame, accepted);
                            if (frame.target.ptr->target->ai) {
                                UnkLaserRequest_l34aa18 request;
                                request.flags = self->weapon_flags;
                                request.collider = hit ? ColliderOf(*hit) : nullptr;
                                if (frame.target.ptr->target->ai->Answer(&request) == 0)
                                    fn_710031d208(reinterpret_cast<base::CountedRef*>(&self->target),
                                                  reinterpret_cast<const base::CountedRef*>(&frame.target));
                            } else {
                                fn_710031d208(reinterpret_cast<base::CountedRef*>(&self->target),
                                              reinterpret_cast<const base::CountedRef*>(&frame.target));
                            }
                            lock = accepted;
                        }
                        update = true;
                    }
                }
            }

            static const CFilePathStrId s_lock_sound("weapons/gotcha.wav", true);
            const CStrId& weapon = *fn_71008407fc(reinterpret_cast<UnkGunComponent*>(self->owner->gun));
            const bool charge = weapon == GameManagerIdTable().field_0x1240;
            if (self->locked != lock && update) {
                self->locked = lock;
                self->locked_time = 0.0f;
                if (lock && self->field_0x692 && !self->grappling) {
                    const bool restarted = Near(self->sound_time, 0.0f, 0.001f);
                    if (self->sound_time > 0.433f || restarted) {
                        static UnkSoundDesc s_sound;
                        PlayLockSound(self, s_sound, s_lock_sound);
                    }
                }
            }
            bool part_on = false;
            if (self->locked) {
                const bool on_enemy = !self->grappling;
                part_on = charge || on_enemy;
            }
            fn_710114ffb8(reinterpret_cast<UnkRinkaControl_ruc*>(fx), kLaserPart_l34aa18, part_on, false);
            if (self->locked) {
                self->locked_time += dt;
                self->misses = 2;
                if (self->field_0x692 && !self->grappling && self->sound_time > 0.433f) {
                    static UnkSoundDesc s_sound;
                    PlayLockSound(self, s_sound, s_lock_sound);
                }
            }

            const CAimComponent::CTunableAim& tunable = g_tunable_aim;
            const Vector3 to(end.x, end.y, start.z);
            const f32 length = Length(to - start);
            const f32 width = lock ? tunable.fLaserLockedScale : tunable.fLaserUnlockedScale;
            base::color::CColor4F inner(1.0f, 1.0f, 1.0f, 1.0f);
            base::color::CColor4F outer(1.0f, 1.0f, 1.0f, 1.0f);
            const bool on_target = lock && !self->grappling;
            if (charge) {
                inner = UnkLaserColor_l34aa18(
                    self->grappling ? tunable.vGrappleLaserLockedColor0 : tunable.vGrappleLaserUnlockedColor0,
                    self->grappling ? tunable.fLaserLockedAlpha0 : tunable.fLaserUnlockedAlpha0);
                outer = UnkLaserColor_l34aa18(
                    self->grappling ? tunable.vGrappleLaserLockedColor2 : tunable.vGrappleLaserUnlockedColor2, 1.0f);
            } else if (locking) {
                const UnkLockonTunable_l34aa18& lockon_tunable = g_tunable_ability_multi_lockon;
                inner = Clamped(on_target ? WithAlpha(lockon_tunable.vColorLocked0, 1.0f)
                                          : WithAlpha(lockon_tunable.vColorUnLocked0, 0.5f));
                outer = Clamped(on_target ? WithAlpha(lockon_tunable.vColorLocked2, 1.0f)
                                          : WithAlpha(lockon_tunable.vColorUnLocked2, 0.5f));
            } else if (self->own_colors) {
                const base::color::CColor4F& own_inner = on_target ? self->inner_colors[0] : self->inner_colors[1];
                const base::color::CColor4F& own_outer = on_target ? self->outer_colors[0] : self->outer_colors[1];
                inner = Clamped(own_inner);
                outer = Clamped(own_outer);
            } else {
                const CVector3D& color0 = on_target ? tunable.vLaserLockedColor0 : tunable.vLaserUnlockedColor0;
                const f32 alpha0 = on_target ? tunable.fLaserLockedAlpha0 : tunable.fLaserUnlockedAlpha0;
                const CVector3D& color2 = on_target ? tunable.vLaserLockedColor2 : tunable.vLaserUnlockedColor2;
                inner = UnkLaserColor_l34aa18(color0, alpha0);
                outer = UnkLaserColor_l34aa18(color2, 1.0f);
            }

            auto* part = reinterpret_cast<UnkLaserPart_l34aa18*>(
                fn_7101152b90(reinterpret_cast<UnkWorld*>(fx), kLaserPart_l34aa18));
            if (part && fn_710114e668(reinterpret_cast<UnkObject*>(fx), part->kind) && self->locked)
                part->SetColor(0, inner, true);
            self->light_color = inner;

            // Along the laser, or toward what the aim is held at.
            Vector3 along = Vector3(end.x, end.y, start.z) - position;
            if (self->aim_at && self->aim_at->target) {
                UnkLaserEntity_l34aa18* target = self->aim_at->target;
                Vector3 at = target->transform.GetTranslation();
                if (self->aim_at_bone != -1 && target->model)
                    fn_710117364c(target->model, reinterpret_cast<const u64*>(&self->aim_at_bone),
                                  reinterpret_cast<UnkGrappleAnswer_b50*>(&at));
                along = at - position;
            }
            const f32 visible_length = length - back;
            const Vector3 heading = Normalized(along);
            Vector3 angles(0.0f, 0.0f, atan2f(heading.y, heading.x));
            if (self->aim_at && self->aim_at->target) {
                const Vector3 flat = Normalized(Vector3(heading.x, heading.y, 0.0f));
                angles.y = -(acosf(Dot(heading, flat)) * Sign(heading.z));
            }
            Helper3_l34aa18(self->laser, position - heading * 30.0f);
            fn_7100145f3c(reinterpret_cast<UnkSwitchObject*>(self->laser), &angles);
            self->laser->SetScale(Vector3((visible_length - 30.0f) * 0.999f, width, width));
            self->laser->SetColor(0, inner, true);
            self->laser->SetColor(2, outer, true);
        }

        self->last_from = self->from;
        self->last_to = self->to;
        self->from = start;
        self->to.x = end.x;
        self->to.y = end.y;
        self->to.z = start.z;
        // What the laser passed over since the last frame, `held` aside.
        if (self->collecting) {
            if (self->collecting_ready) {
                UnkTileOutline outline;
                UnkLaserPoint_l34aa18 last_from(self->last_from);
                UnkLaserPoint_l34aa18 last_to(self->last_from + (self->last_to - self->last_from) * 1.3f);
                const CVector2D corner = Helper2_l34aa18(UnkLaserPoint_l34aa18(self->to - self->from), 1.3f) + last_to;
                UnkLaserPoint_l34aa18 to(self->from + (self->to - self->from) * 1.3f);
                UnkLaserPoint_l34aa18 from(self->from);
                AddPoint(outline, last_from);
                AddPoint(outline, last_to);
                AddPoint(outline, corner);
                AddPoint(outline, to);
                AddPoint(outline, from);
                fn_7100119f98(&outline, true);
                UnkLaserPolygon_l34aa18 polygon;
                fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(&polygon), &outline);
                polygon.field_0x98 = true;

                UnkLaserOverlaps_l34aa18 overlaps;
                if (QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x81481, reinterpret_cast<UnkShape*>(&polygon),
                                                                  reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680),
                                                                  &overlaps, 0)) {
                    for (UnkLaserHit_l34aa18* it = overlaps.hits.begin(); it != overlaps.hits.end(); ++it) {
                        UnkLaserCollider_l34aa18* collider = it->object.ptr ? it->object.ptr->target : nullptr;
                        if (!collider)
                            continue;
                        UnkLaserBody_l34aa18* body = collider->body;
                        if (!body)
                            continue;
                        const Vector3 offset = it->point - self->from;
                        if (!IsCollisionBody(body))
                            continue;
                        UnkLaserEntity_l34aa18* entity = body->entity;
                        if (held && entity == held)
                            continue;
                        UnkLaserRequest_l34aa18 request;
                        request.flags = self->weapon_flags;
                        request.collider = collider;
                        if (!entity || !fn_7100d7bea0(reinterpret_cast<UnkActor*>(entity), 1))
                            continue;

                        // Something else in the way hides it.
                        UnkHitSegment2D segment(reinterpret_cast<const CVector2D&>(self->from),
                                                reinterpret_cast<const CVector2D&>(it->point));
                        UnkLaserQuery_l34aa18 query(self->from);
                        if (fn_7100d5c518(tree, 0x80481, reinterpret_cast<const UnkBox*>(&segment), &query, 2) &&
                            ColliderOf(query.hit) != ColliderOf(*it)) {
                            const Vector3 in_the_way = query.hit.point - self->from;
                            if (LengthSq(offset) > LengthSq(in_the_way) + 100.0f)
                                continue;
                        }
                        if (entity->life) {
                            if (!entity->life->Accepts(collider))
                                continue;
                            if (entity->ai && entity->ai->Answer(&request) != 0)
                                continue;
                        }

                        UnkLaserEntityRef_l34aa18 ref(reinterpret_cast<base::RefCounted*>(
                            fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(entity))));
                        if (!(self->target.ptr && self->target.ptr->target))
                            fn_710031d208(reinterpret_cast<base::CountedRef*>(&self->target),
                                          reinterpret_cast<const base::CountedRef*>(&ref));
                        if (!Contains(self->passed, ref))
                            self->passed.PushBack(ref);
                    }
                } else if (self->target.ptr && self->target.ptr->target) {
                    self->passed.PushBack(self->target);
                }
            } else if (self->delay <= 0.0f) {
                self->collecting_ready = true;
            }
        }
    } else {
        fn_7100343eb4(reinterpret_cast<UnkAim_7100343ca8*>(self));
        self->delay = 0.01f;
    }
    fn_710034e22c(reinterpret_cast<UnkAimLightSelf_l34e22c*>(self));
}
