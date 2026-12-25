// CDemolitionBlockLifeComponent unit (tools/tu_map.py unit 1374): a hit on the block. A hit on its husk breaks
// the husk off (the collider, the sounds, the blackboard flag, the materials and an effect at each matching
// part); a hit on the block itself counts down the hits left, moves the phase on and breaks the block with
// the linked one at zero. Returns 1 when the hit counted.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/CountedRef.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/PropertyBlackboardIds.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "base/snd/SoundHandle.h"
#include "game/CAbilityShinespark.h"
#include "game/CActorComponent.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CBlackboard.h"
#include "game/CCollisionComponent.h"
#include "game/CDamageSourceFactor.h"
#include "game/CDemolitionBlockLifeComponent.h"
#include "game/CGameLink.h"
#include "game/CLifeComponent.h"
#include "game/CMaterialFXComponent.h"
#include "game/CScenario.h"
#include "game/DamageRequest.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameManager.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU108.h"
#include "game/UnkTU134.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU253.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU341.h"
#include "game/UnkTU365.h"
#include "game/UnkTU57.h"
#include "game/UnkTUInit.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkTypedValue.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"
#include "../../game_aca57c/UnkBufferString.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::CVector4D;
using base::math::Matrix44;
using base::math::Vector3;

// The unit's data (its statics, merged into one block).
struct UnkDemolitionBlockLifeTU {
    UnkTUHeader header;
    CStrId destroyed;               // 0x18
    CStrId explosion;               // 0x20
    CStrId material;                // 0x28
    CFilePathStrId dissolve_fx;     // 0x30
    u64 field_0x38;
    CRntString phase_one_two_sound;  // 0x40
    CRntString phase_one_one_sound;  // 0x70
    CRntString phase_two_one_sound;  // 0xa0
    UnkReflType type;  // 0xd0
};

// The bone the effect plays at, two timeline ids and the suffix of a husk without one.
extern const u64 g_unk_710164b050;
extern const u64 g_unk_710164b058;
extern const u64 g_unk_710164b018;
__attribute__((visibility("hidden"))) extern const char g_unk_710164b060[];

struct UnkAreaObject_b189;
struct UnkAreaMgr_b189;
UnkAreaObject_b189* fn_7100eeb730(UnkAreaMgr_b189* self, const base::math::CVector2D* pos);

struct UnkDemolitionLife_l8c6634;
void fn_71008c6634(UnkDemolitionLife_l8c6634* self, bool blend);

struct UnkRefl_fn_710031cd8c;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710031cd8c>(void*);

enum : u32 {
    kHitPierces_l8c6bcc = 0x20,
    kHitExplodes_l8c6bcc = 0x200,
    kHitIsStrong_l8c6bcc = 0x8000000,
};

struct UnkDemolitionShape_l8c6bcc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();  // 0x18: 0x10 is a list of polygons
};

struct UnkDemolitionPolygon_l8c6bcc {
    u8 data[0x48];
};

struct UnkDemolitionPolygons_l8c6bcc : UnkDemolitionShape_l8c6bcc {
    u8 pad_0x8[0xa8 - 0x8];
    UnkDemolitionPolygon_l8c6bcc* polygons;  // 0xa8
    u32 count;                               // 0xb0
};

struct UnkDemolitionCollider_l8c6bcc {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* component;  // 0x10
    u8 pad_0x18[0x20 - 0x18];
    CStrId name;  // 0x20
    u8 pad_0x28[0x6a - 0x28];
    bool disabled;  // 0x6a
    u8 pad_0x6b[0x158 - 0x6b];
    UnkDemolitionShape_l8c6bcc* shape;  // 0x158
};
static_assert(__builtin_offsetof(UnkDemolitionCollider_l8c6bcc, shape) == 0x158, "layout");

// A record of the collision component: the name it goes by and its collider.
struct UnkDemolitionRecord_l8c6bcc {
    CStrId name;
    u8 pad_0x8[0x28 - 0x8];
    UnkDemolitionCollider_l8c6bcc* collider;  // 0x28
};

struct UnkDemolitionAttacker_l8c6bcc {
    u8 pad_0x0[0x38];
    Transform xform;
};

struct UnkDemolitionPart_l8c6bcc {
    CStrId name;
};

struct UnkDemolitionTint_l8c6bcc {
    u8 pad_0x0[0x30];
    CVector4D* colour;  // 0x30
};

struct UnkDemolitionNode_l8c6bcc {
    u8 pad_0x0[0x10];
    CStrId name;  // 0x10
    u8 pad_0x18[0x240 - 0x18];
    CVector4D colour;  // 0x240
    u8 pad_0x250[0x2e0 - 0x250];
    UnkDemolitionTint_l8c6bcc* tint;  // 0x2e0
};

struct UnkDemolitionNodes_l8c6bcc {
    u8 pad_0x0[0x2c];
    u32 count;  // 0x2c
    u8 pad_0x30[0x48 - 0x30];
    UnkDemolitionNode_l8c6bcc** nodes;  // 0x48
};

struct UnkDemolitionResource_l8c6bcc {
    char bones[0x78];                   // 0x0: what fn_71001c1694 looks a bone up in
    UnkDemolitionNodes_l8c6bcc* nodes;  // 0x78
};

struct UnkDemolitionModelData_l8c6bcc {
    u8 pad_0x0[0x138];
    UnkDemolitionResource_l8c6bcc* resource;  // 0x138
};

struct UnkDemolitionModel_l8c6bcc {
    u8 pad_0x0[0x50];
    UnkDemolitionModelData_l8c6bcc* data;  // 0x50
};

struct UnkDemolitionOwner_l8c6bcc {
    u8 pad_0x0[0x1b5];
    bool field_0x1b5;
    u8 pad_0x1b6[0x288 - 0x1b6];
    UnkTable_926874* material_fx;  // 0x288
    u8 pad_0x290[0x2a0 - 0x290];
    UnkCollisionContainer* collision;  // 0x2a0
};

// What the component's definition gives: the factors of the damage kinds, a value for each phase and the
// events a hit sends.
struct UnkDemolitionDef_l8c6bcc {
    u8 pad_0x0[0xa8];
    u8 factors[0x11c - 0xa8];  // 0xa8
    f32 husk_value;            // 0x11c
    f32 phase_two_value;       // 0x120
    f32 phase_three_value;     // 0x124
    f32 strong_value;          // 0x128
    u8 pad_0x12c[0x138 - 0x12c];
    CStrId husk_event;  // 0x138
    CStrId hit_event;   // 0x140
};

struct UnkDemolitionLife_l8c6bcc {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkDemolitionOwner_l8c6bcc* owner;  // 0x30
    u8 pad_0x38[0x68 - 0x38];
    f32 field_0x68;
    u8 pad_0x6c[0x70 - 0x6c];
    s32 field_0x70;
    u8 pad_0x74[0x258 - 0x74];
    base::reflection::PropertyBlackboardIds blackboard_ids;  // 0x258
    UnkDemolitionDef_l8c6bcc* def;                           // 0x290
    u8 intact_sound[0x18];                                   // 0x298
    u8 husk_sound[0x18];                                     // 0x2b0
    u8 bare_sound[0x18];                                     // 0x2c8
    u8 pad_0x2e0[0x300 - 0x2e0];
    base::snd::SoundHandle bare_sound_handle;  // 0x300
    u8 pad_0x310[0x358 - 0x310];
    s32 hits_left;                         // 0x358
    UnkDemolitionNode_l8c6bcc* node;       // 0x360
    u8 pad_0x368[0x3a0 - 0x368];
    s32 phase;                             // 0x3a0
    CGameLink<UnkWeakTarget> other_block;  // 0x3a8

    void Break(u32 mode, DamageRequest* hit) {
        (*reinterpret_cast<void (***)(UnkDemolitionLife_l8c6bcc*, u32, DamageRequest*)>(this))[0x1c0 / 8](this, mode,
                                                                                                          hit);
    }
    bool Accepts(DamageRequest* hit) {
        return (*reinterpret_cast<bool (***)(UnkDemolitionLife_l8c6bcc*, DamageRequest*)>(this))[0x1d8 / 8](this, hit);
    }
    u32 OnAccepted(DamageRequest* hit) {
        return (*reinterpret_cast<u32 (***)(UnkDemolitionLife_l8c6bcc*, DamageRequest*)>(this))[0x1e0 / 8](this, hit);
    }
    void OnRejected(DamageRequest* hit) {
        (*reinterpret_cast<void (***)(UnkDemolitionLife_l8c6bcc*, DamageRequest*)>(this))[0x1e8 / 8](this, hit);
    }
};
static_assert(__builtin_offsetof(UnkDemolitionLife_l8c6bcc, hits_left) == 0x358, "layout");
static_assert(__builtin_offsetof(UnkDemolitionLife_l8c6bcc, other_block) == 0x3a8, "layout");

// A string on 0x100 bytes of inline storage: a copy, a part of a text or a C string.
struct UnkDemolitionText_l8c6bcc : UnkBufferString<0x100, g_inline_string_256_allocator_vtable> {
    explicit UnkDemolitionText_l8c6bcc(const CRntString& other) { CRntString_Assign(Str(), &other); }
    explicit UnkDemolitionText_l8c6bcc(const char* str) { CRntString_AssignCString(Str(), str); }
    UnkDemolitionText_l8c6bcc(const char* str, u32 length) { CRntString_AssignPrefix(Str(), str, length); }
};

// What a material's change is filed under.
struct UnkMaterialKey_l8c6bcc {
    u64 field_0x0;
    CStrId part;  // 0x8
    u32 index;    // 0x10
    u32 field_0x14;

    explicit UnkMaterialKey_l8c6bcc(u32 i) : field_0x0(0), part(CStrId::Empty()), index(i), field_0x14(1) {}

    operator const UnkKey&() const { return reinterpret_cast<const UnkKey&>(*this); }
};

// The sub-area manager, created on first use.
static inline UnkManager* SubAreaManager_l8c6bcc() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

static inline UnkShapeTester_A5_b68* Tester_l8c6bcc() {
    UnkShapeTester_A5_b68* tester = g_unk_71726a47a0;
    if (!tester) {
        tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return tester;
}

static inline UnkModelManager* ModelManager_l8c6bcc() {
    UnkModelManager* manager = g_unk_71726b0cd8;
    if (!manager) {
        manager = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(manager);
        g_unk_71726b0cd8 = manager;
    }
    return manager;
}

static inline Matrix44 TransformOf_l8c6bcc(UnkDemolitionCollider_l8c6bcc* collider) {
    return fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider));
}

// The shape test with both transforms given as matrices.
static inline UnkColliderResult TestShapes_l8c6bcc(UnkShapeTester_A5_b68* tester, void* shape,
                                                   const Matrix44& transform, void* other,
                                                   const Matrix44& other_transform) {
    return fn_7100d51368(tester, shape, const_cast<Matrix44*>(&transform), other, other_transform, nullptr, 0);
}

// 1 when one of the area's polygons holds the collider's position, else 0.
static inline u32 PolygonsHold_l8c6bcc(UnkDemolitionPolygons_l8c6bcc* list, DamageRequest* hit) {
    u32 inside = 0;
    for (UnkDemolitionPolygon_l8c6bcc* polygon = list->polygons; polygon != list->polygons + list->count; ++polygon) {
        const Matrix44 m = TransformOf_l8c6bcc(static_cast<UnkDemolitionCollider_l8c6bcc*>(hit->field_0x60));
        const CVector3D position{m.m[3], m.m[7], m.m[11]};
        CVector2D point;
        fn_710007b430(&point, &position);
        if (fn_7100116de0(reinterpret_cast<UnkEntry*>(polygon), &point, 1, 1, 1.0f))
            inside = 1;
    }
    return inside;
}

// A collider is in the area when a polygon holds its position or the shapes touch.
static inline bool IsInArea_l8c6bcc(bool held, bool touched) {
    return held || touched;
}

// The string of an id; reading it counts a use.
static inline const CRntString& StringOf_l8c6bcc(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// Whether the name contains `str` (an empty name doesn't); reading it counts a use of the string.
static inline bool NameHas_l8c6bcc(const CStrId& name, const char* str) {
    ++name.data->reads;
    if (name.data == &g_string_pool->empty)
        return false;
    return CRntString_Contains(&name.data->String(), str);
}

static inline bool NameHas_l8c6bcc(const CStrId& name, const CStrId& other) {
    ++name.data->reads;
    if (name.data == &g_string_pool->empty)
        return false;
    return CRntString_Contains(&name.data->String(), other.Text());
}

// The last character of a name that is not empty.
static inline char LastCharOf_l8c6bcc(const CStrId& name) {
    const u32 length = name.data->String().length;
    return name.Text()[length - 1];
}

static inline void CopyUpper_l8c6bcc(const char* text, char* out) {
    out[0] = '\0';
    const u32 length = strlen(text);
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            const char c = text[i];
            out[i] = c >= 'a' && c <= 'z' ? c - 0x20 : c;
        }
        out[length] = '\0';
    }
}

static inline UnkDemolitionText_l8c6bcc UpperText_l8c6bcc(const UnkDemolitionText_l8c6bcc& text) {
    char upper[0x100];
    CopyUpper_l8c6bcc(text.Str()->data, upper);
    return UnkDemolitionText_l8c6bcc(upper);
}

// The index of `key`, or the count when it is not there.
static inline u64 IndexOf_l8c6bcc(const CStrId* keys, u32 count, const StringPoolEntry* key) {
    for (u64 i = 0; i < count; i++) {
        if (keys[i].data == key)
            return i;
    }
    return count;
}

// Stores a flag under `name` in a section of the blackboard.
static inline void StoreFlag_l8c6bcc(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, bool flag) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = &flag;
            fn_7100332c80(s, name, &v);
        }
    }
}

static inline UnkDemolitionModel_l8c6bcc* ModelOf_l8c6bcc(UnkDemolitionOwner_l8c6bcc* owner) {
    return reinterpret_cast<UnkDemolitionModel_l8c6bcc*>(fn_7100233684(reinterpret_cast<UnkStruct_7100233684*>(owner)));
}

static inline u32 PartCount_l8c6bcc(UnkDemolitionResource_l8c6bcc* resource) {
    return fn_71001c1440(reinterpret_cast<UnkPowerBombPartList_ovb0127*>(resource));
}

static inline UnkDemolitionPart_l8c6bcc* PartAt_l8c6bcc(UnkDemolitionResource_l8c6bcc* resource, u32 index) {
    return reinterpret_cast<UnkDemolitionPart_l8c6bcc*>(
        fn_71001c1450(reinterpret_cast<UnkPowerBombPartList_ovb0127*>(resource), index));
}

static inline void SetIdentity_l8c6bcc(Matrix44* m) {
    *m = Matrix44{};
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

// A vector handed to the spawn helper by value.
struct UnkPlacementVector_l8c6bcc : CVector3D {
    UnkPlacementVector_l8c6bcc(const CVector3D& v) : CVector3D(v) {}
    ~UnkPlacementVector_l8c6bcc() {}
};

static inline void PlayEffect_l8c6bcc(UnkModelManager* manager, const void* path, UnkPlacementVector_l8c6bcc position,
                              UnkPlacementVector_l8c6bcc rotation, UnkPlacementVector_l8c6bcc scale) {
    if (UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, 0, 1)) {
        fx->vtable->set_position(fx, reinterpret_cast<const Vector3*>(&position));
        fx->vtable->set_rotation(fx, reinterpret_cast<const Vector3*>(&rotation));
        fx->vtable->set_scale(fx, reinterpret_cast<const Vector3*>(&scale));
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, true);
        fx->vtable->set_speed(fx, -1.0f);
        fn_71011a9bb4(manager, fx);
    }
}

static inline void NotifyTimeline_l8c6bcc(UnkDemolitionLife_l8c6bcc* self, const u64* key) {
    fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), key, false);
}

static inline void SendEvent_l8c6bcc(const CStrId& event, DamageRequest* hit) {
    if (event.data != &g_string_pool->empty)
        fn_7100e038b0(g_unk_7101d47310, const_cast<CStrId*>(&event), reinterpret_cast<UnkVec*>(&hit->field_0x78), 0);
}

// The object the link refers to, resolving a pending link first.
static inline UnkWeakTarget* LinkedObject_l8c6bcc(CGameLink<UnkWeakTarget>& link) {
    if (link.state == 1) {
        {
            UnkRefPtr ref = fn_710023b580(&link.callbacks);
            fn_7100234f78(&link.handle, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link.state = 2;
    }
    return link.Target();
}

u32 fn_71008c6bcc(UnkDemolitionLife_l8c6bcc* self, DamageRequest* hit) {
    if (fn_7101161088(self) || self->field_0x70 == 2 || self->owner->field_0x1b5)
        return 0;
    if (self->hits_left <= 0)
        return 0;
    if (!fn_710024fbc8(self))
        return 0;
    if (!hit->field_0x60)
        return 0;

    UnkDemolitionCollider_l8c6bcc* area;
    {
        UnkManager* areas = SubAreaManager_l8c6bcc();
        const Vector3 position =
            reinterpret_cast<UnkDemolitionAttacker_l8c6bcc*>(hit->source->target)->xform.GetTranslation();
        CVector2D point;
        fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&position));
        area = reinterpret_cast<UnkDemolitionCollider_l8c6bcc*>(
            fn_7100eeb730(reinterpret_cast<UnkAreaMgr_b189*>(areas), &point));
    }
    if (area) {
        UnkShapeTester_A5_b68* tester = Tester_l8c6bcc();
        const UnkColliderResult result =
            TestShapes_l8c6bcc(tester, area->shape, TransformOf_l8c6bcc(area),
                       static_cast<UnkDemolitionCollider_l8c6bcc*>(hit->field_0x60)->shape,
                       TransformOf_l8c6bcc(static_cast<UnkDemolitionCollider_l8c6bcc*>(hit->field_0x60)));
        UnkDemolitionShape_l8c6bcc* shape = area->shape;
        UnkDemolitionPolygons_l8c6bcc* polygons =
            shape->GetKind() == 0x10 ? static_cast<UnkDemolitionPolygons_l8c6bcc*>(shape) : nullptr;
        if (!IsInArea_l8c6bcc(polygons && (PolygonsHold_l8c6bcc(polygons, hit) & 1), result.bits & 1))
            return 0;
    }

    if (hit->field_0xb4 & kHitExplodes_l8c6bcc) {
        auto* by = static_cast<UnkDemolitionCollider_l8c6bcc*>(hit->field_0x98);
        if (by && by->name == g_unk_7172730d30.explosion)
            return 0;
    }

    base::reflection::ReflectedObject* component =
        static_cast<UnkDemolitionCollider_l8c6bcc*>(hit->field_0x60)->component;
    if (!component)
        return 0;
    if (!fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()))
        return 0;

    u32 counted;
    {
        const CStrId part = *fn_7100864018(reinterpret_cast<UnkCollisionContainer*>(component), hit->field_0x60);
        if (part == CStrId("HUSK", true)) {
            const CStrId collider(static_cast<UnkDemolitionCollider_l8c6bcc*>(hit->field_0x60)->name);
            if (UnkCollisionObject* husk = fn_71008640a4(self->owner->collision, &collider)) {
                fn_7100d35a98(reinterpret_cast<UnkEntry*>(husk), false);
                fn_7100d7c548(reinterpret_cast<UnkActor*>(self->owner),
                              reinterpret_cast<UnkStrIdPathPair*>(self->husk_sound), 0.2f, 0.0f);
                self->bare_sound_handle =
                    fn_7100d7c45c(reinterpret_cast<UnkEntityWithSound*>(self->owner), self->bare_sound, nullptr, 0);
                UnkGameManager* manager = g_unk_7101d47310;
                CBlackboard* blackboard = &manager->field_0x968;
                const CStrId section = fn_71011a2fbc(manager->field_0x608);
                const u64 index = IndexOf_l8c6bcc(self->blackboard_ids.ids.keys, self->blackboard_ids.ids.count,
                                          g_unk_7172730cc0.name.data);
                StoreFlag_l8c6bcc(blackboard, section,
                          reinterpret_cast<UnkPropertyName*>(&self->blackboard_ids.ids.values[index]), true);
            }
            const CRntString& text = StringOf_l8c6bcc(collider);
            const u32 start = CRntString_FindLastChar(&StringOf_l8c6bcc(collider), '_', -1);
            const u32 length = text.length - start;
            const CStrId suffix(*UpperText_l8c6bcc(UnkDemolitionText_l8c6bcc(text.data + start, length)).Str(), true);
            if (suffix.data->String().length) {
                const char last = LastCharOf_l8c6bcc(suffix);
                UnkDemolitionModel_l8c6bcc* model = ModelOf_l8c6bcc(self->owner);
                if (UnkDemolitionModelData_l8c6bcc* data = model ? model->data : nullptr) {
                    for (u32 i = 0; i < PartCount_l8c6bcc(data->resource); ++i) {
                        UnkDemolitionPart_l8c6bcc* piece = PartAt_l8c6bcc(data->resource, i);
                        if (!piece->name.data->String().length || last != LastCharOf_l8c6bcc(piece->name) ||
                            !NameHas_l8c6bcc(piece->name, suffix))
                            continue;
                        const u32 node_count = data->resource->nodes->count;
                        for (u32 j = 0; j < node_count; ++j) {
                            UnkDemolitionNode_l8c6bcc* node = data->resource->nodes->nodes[j];
                            if (node && NameHas_l8c6bcc(node->name, g_unk_7172730d30.material))
                                fn_7100926874(self->owner->material_fx, UnkMaterialKey_l8c6bcc(j), 0,
                                              CVector4D{0.0f, 0.0f, 0.0f, 0.8f}, CVector4D{0.0f, 0.0f, 0.0f, 0.0f}, 1,
                                              0, 0.6f);
                        }
                        UnkDemolitionResource_l8c6bcc* resource = data->resource;
                        Matrix44 bone;
                        SetIdentity_l8c6bcc(&bone);
                        if (fn_71001c1694(resource->bones, &g_unk_710164b050, bone.m)) {
                            PlayEffect_l8c6bcc(ModelManager_l8c6bcc(), &g_unk_7172730d30.dissolve_fx,
                                       CVector3D{bone.m[3], bone.m[7], bone.m[11]} + CVector3D{0.0f, 0.0f, 300.0f},
                                       g_unk_710164779c, CVector3D{1.0f, 1.0f, 1.0f});
                        }
                    }
                }
            }
            self->field_0x68 =
                hit->field_0xb4 & kHitIsStrong_l8c6bcc ? self->def->strong_value : self->def->husk_value;
            SendEvent_l8c6bcc(self->def->husk_event, hit);
            counted = (hit->field_0xb4 & kHitPierces_l8c6bcc) != 0;
        } else if (part == CStrId("HIT", true) && self->Accepts(hit)) {
            const UnkDemolitionText_l8c6bcc name(
                StringOf_l8c6bcc(static_cast<UnkDemolitionCollider_l8c6bcc*>(hit->field_0x60)->name));
            const u32 start = CRntString_Find(name.Str(), "hit", 0) + 3;
            const u32 length = name.Str()->length - start;
            UnkDemolitionText_l8c6bcc suffix(name.Str()->data + start, length);
            base::global::CRntVector<UnkDemolitionRecord_l8c6bcc*> husks(0xf);
            {
                const CStrId husk("HUSK", true);
                CCollisionComponent_CollectRecordsBySecondaryId(
                    reinterpret_cast<UnkStruct_71008651c8*>(component),
                    reinterpret_cast<void* const*>(&husk), reinterpret_cast<UnkOut_71008651c8*>(&husks));
            }
            counted = 0;
            if (husks.count == 0) {
                NotifyTimeline_l8c6bcc(self, &g_unk_710164b058);
                counted = 1;
            } else {
                if (!suffix.Str()->data || !*suffix.Str()->data)
                    CRntString_AssignCString(suffix.Str(), g_unk_710164b060);
                const u32 count = husks.count;
                for (u32 i = 0; i < count; ++i) {
                    UnkDemolitionCollider_l8c6bcc* husk = husks.GrowAt(i)->collider;
                    if (NameHas_l8c6bcc(husks.GrowAt(i)->name, suffix.Str()->data)) {
                        if (!husk || !husk->disabled) {
                            NotifyTimeline_l8c6bcc(self, &g_unk_710164b058);
                            counted = 1;
                        }
                        break;
                    }
                }
            }
            if (hit->field_0xb4 & kHitPierces_l8c6bcc)
                counted = 1;
            husks.Free();
        } else {
            const f32 factor = CDamageSourceFactor_GetFactorForDamageFlags(
                reinterpret_cast<UnkRobotSoldierTable_A2_b69*>(self->def->factors), hit->field_0xb4);
            fn_71008c1538(reinterpret_cast<UnkRequest*>(hit), factor * hit->amount);
            if (self->Accepts(hit)) {
                counted = self->OnAccepted(hit);
            } else {
                self->OnRejected(hit);
                counted = 0;
            }
        }
    }
    if (counted != 1)
        return counted;

    SendEvent_l8c6bcc(self->def->hit_event, hit);
    const u32 flags = hit->field_0xb4;
    if (flags & (kHitIsStrong_l8c6bcc | kHitPierces_l8c6bcc)) {
        self->hits_left = 0;
        self->phase = 4;
    }
    switch (self->phase) {
    case 2:
        if (UnkDemolitionNode_l8c6bcc* node = self->node) {
            const f32 x = node->colour.x;
            const f32 z = node->colour.z;
            const f32 w = node->colour.w;
            const CVector4D colour = {x, 10.0f, z, w};
            fn_710007b518(&node->colour, &colour);
            if (UnkDemolitionTint_l8c6bcc* tint = node->tint)
                *tint->colour = colour;
        }
        if (!(flags & kHitIsStrong_l8c6bcc))
            self->field_0x68 = self->def->phase_two_value;
        self->phase = 3;
        break;
    case 3:
        NotifyTimeline_l8c6bcc(self, &g_unk_710164b018);
        if (!(flags & kHitIsStrong_l8c6bcc))
            self->field_0x68 = self->def->phase_three_value;
        self->phase = 4;
        break;
    case 4:
        self->phase = 1;
        break;
    }
    if (--self->hits_left <= 0) {
        self->Break(0, hit);
        if (LinkedObject_l8c6bcc(self->other_block)) {
            auto* other = reinterpret_cast<UnkDemolitionLife_l8c6bcc*>(
                base::reflection::refl_FindTyped<UnkRefl_fn_710031cd8c>(LinkedObject_l8c6bcc(self->other_block)));
            if (other) {
                other->hits_left = 0;
                other->Break(0, hit);
            }
        }
    } else {
        fn_71008c6634(reinterpret_cast<UnkDemolitionLife_l8c6634*>(self), true);
    }
    return 1;
}
