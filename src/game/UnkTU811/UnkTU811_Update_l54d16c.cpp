// CEmmyAIComponent unit (UnkTU811): the E.M.M.I.'s update. It follows the zones and doors the target stands in,
// closes the navigation mesh behind the target, runs the timers and the behaviour tree, reports the grab's camera
// moments and sets the animation's play rate. Names and layouts are placeholders.
#include <math.h>

#include "base/CountedRef.h"
#include "base/DeferredSet.h"
#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CCharClassTweakPlayRateTrack.h"
#include "game/CEnemyMovement.h"
#include "game/CGrabComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/PropertyBag.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU140.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU365.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "game_s2/UnkChargeComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkArray_0x4;
struct UnkEmmyAI_b0193;
struct UnkEmmyAI_l54b5f4;
struct UnkEmmyAI_l54fa58;
struct UnkEmmyAI_l54fcd4;
struct UnkEmmyAI_l540ad4;
struct UnkEmmyAI_l54d16c;
struct UnkHashTable;
struct UnkLogicShape_A5_b68;
struct UnkMovementTarget_c4;
struct UnkNavMeshBox;
struct UnkObjectTracker;
struct UnkShapeObject_A5_b68;
struct UnkTimedValues_l030e08;
struct UnkUnit794_A3_b70;
template <u32 N>
struct UnkNavMeshIdList;

const base::reflection::CClass* fn_7100c16f08();  // CCharClassEmmyIgnoreStaggerTimeTrack::refl_GetClass
const base::reflection::CClass* fn_7100c18648();  // CCharClassEmmyTunnelTransitionTrack::refl_GetClass
bool CLogicShapeComponent_TestObjectPositionAgainstShape(UnkLogicShape_A5_b68* self, const UnkShapeObject_A5_b68* obj);
const base::global::CStrId* fn_7101177cac(UnkAnimationComponent* self, u64 key);
bool fn_7100daaba0(UnkManager_71726af468* self, u32 value, CStrId name);
void fn_710002fe64(UnkGuiKeyList* list, CStrId* key, f32 value);
void fn_7100030e08(UnkTimedValues_l030e08* self, f32 dt);
void fn_710027a92c(UnkNavMesh* self, const UnkNavMeshBox* box, u32 flags, u32, u32, UnkNavMeshIdList<1024>* out);
void fn_71002885e8(void* self, const UnkArray_0x4* entries);
void fn_7100288904(void* self, const UnkArray_0x4* entries);
void fn_71002b1c7c(UnkObjectTracker* self, u64 object);
void fn_71002b1de0(void* group, void* entry);
void fn_71002b2638(void* object);
void fn_71002b26fc(UnkHashTable* self, u16 id, u8 kind);
struct UnkMarkerUpdater_4f37bc;
void fn_71004f37bc(UnkMarkerUpdater_4f37bc* self, f32 dt);
void fn_71005006c0(UnkUnit794_A3_b70* self, f32 value);
void fn_7100540ad4(UnkEmmyAI_l540ad4* self);
bool fn_71005416bc(UnkStepper* self, bool flag);
void fn_71005455e8(UnkEmmyAI_b0193* self);
void fn_710054b5f4(UnkEmmyAI_l54b5f4* self, f32 dt);
void fn_710054f8e8(UnkEmmyAI_l54d16c* self);
void fn_710054fa58(UnkEmmyAI_l54fa58* self, f32 dt);
void fn_710054fcd4(UnkEmmyAI_l54fcd4* self);
bool fn_7100550644(UnkEmmyAI_l54d16c* self, f32* distance, bool flag);
void fn_7100566480(base::DeferredSet<base::DeferredCallback<u32>>* s, const u32* arg);
void fn_710117a110(UnkMovementTarget_c4* target, const base::global::CStrId* id);

extern const CStrId g_unk_71726e1f70[3] __attribute__((visibility("hidden")));  // the tunnel colliders' names
extern const CStrId g_unk_71726e2008 __attribute__((visibility("hidden")));     // the look distance's parameter
extern CStrId g_unk_71726e2090 __attribute__((visibility("hidden")));           // the grab's camera

// The object a link leads to: a scene object with the key the navigation mesh files it under.
struct UnkLinked_l54d16c {
    u8 pad_0x0[0x30];
    void* key;  // 0x30
};

struct UnkLinkHandle_l54d16c : base::RefCounted {
    UnkLinked_l54d16c* target;  // 0x10
};

// A link to an object of the scene (CGameLink's layout), resolved on first use.
struct UnkLink_l54d16c {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30: 1 until resolved, then 2
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38

    UnkLinked_l54d16c* Get() {
        if (state == 1) {
            {
                UnkRefPtr fresh = fn_710023b580(source);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        auto* h = static_cast<UnkLinkHandle_l54d16c*>(handle.ptr);
        return h ? h->target : nullptr;
    }
};
static_assert(sizeof(UnkLink_l54d16c) == 0x40, "UnkLink_l54d16c layout");

// A zone the target can enter: the edges of the mesh it closes and the central unit's doors it opens.
struct UnkZone_l54d16c {
    u8 pad_0x0[0x8];
    UnkLink_l54d16c entry;  // 0x8
    UnkLink_l54d16c exit;   // 0x48
    base::global::CRntVector<UnkLink_l54d16c> edges;  // 0x88
    base::global::CRntVector<CStrId> doors;           // 0xb0
    bool active;                                      // 0xd8
};
static_assert(__builtin_offsetof(UnkZone_l54d16c, doors) == 0xb0, "UnkZone_l54d16c layout");
static_assert(__builtin_offsetof(UnkZone_l54d16c, active) == 0xd8, "UnkZone_l54d16c layout");

// A navigation mark and the group of marks a shape switches.
struct UnkNavMark_l54d16c {
    bool set;
    u8 pad_0x1[0xff];
};

struct UnkNavGroup_l54d16c {
    u8 pad_0x0[0x70];
    UnkLink_l54d16c shape;  // 0x70
    bool dirty;             // 0xb0
    base::global::CRntVector<UnkNavMark_l54d16c> marks;  // 0xb8
};
static_assert(__builtin_offsetof(UnkNavGroup_l54d16c, marks) == 0xb8, "UnkNavGroup_l54d16c layout");

struct UnkNavGroupName_l54d16c {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

// The mesh's edges by key: two arrays side by side.
struct UnkNavEntry_l54d16c {
    u8 pad_0x0[0x28];
};

struct UnkNavEntryMap_l54d16c {
    UnkNavEntry_l54d16c* entries;  // 0x0
    void** keys;                   // 0x8
    u32 count;                     // 0x10

    UnkNavEntry_l54d16c* End() { return &entries[count]; }

    UnkNavEntry_l54d16c* Find(void* const& key) {
        for (u64 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &entries[i];
        }
        return End();
    }

    // The entry of the key, or null.
    UnkNavEntry_l54d16c* Get(void* const& key) {
        UnkNavEntry_l54d16c* entry = Find(key);
        return entry != End() ? entry : nullptr;
    }
};

struct UnkNavMeshView_l54d16c {
    u8 pad_0x0[0x310];
    UnkNavEntryMap_l54d16c edges;  // 0x310
};

struct UnkNavBox_l54d16c {
    CVector2D min;
    CVector2D max;
};

struct UnkLife_l54d16c {
    void** vtable;
    u8 pad_0x8[0x68];
    u32 state;  // 0x70

    void vf_0x180(bool a, bool b) {
        reinterpret_cast<void (*)(UnkLife_l54d16c*, bool, bool)>(vtable[0x180 / 8])(this, a, b);
    }
};

struct UnkPlace_l54d16c {
    void** vtable;

    UnkNavMeshCell* GetCell() {
        return reinterpret_cast<UnkNavMeshCell* (*)(UnkPlace_l54d16c*)>(vtable[0x2d0 / 8])(this);
    }
};

struct UnkTargetMovement_l54d16c {
    u8 pad_0x0[0x10c];
    f32 heading;  // 0x10c
    u8 pad_0x110[0x8];
    f32 speed;  // 0x118
    u8 pad_0x11c[0x3a8 - 0x11c];
    bool steered;  // 0x3a8
};

struct UnkMoveState_l54d16c {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
    u8 pad_0x14[0x1d0 - 0x14];
    UnkSegment2D edge;  // 0x1d0
};

struct UnkMoveStates_l54d16c {
    u8 pad_0x0[0x2d08];
    UnkMoveState_l54d16c* current;  // 0x2d08
    u8 pad_0x2d10[0x8];
    base::UnkCountedArray<UnkMoveState_l54d16c*, 16> states;  // 0x2d18

    UnkMoveState_l54d16c* Find(u32 id) { return id <= 14 ? base::FindState(states, id) : nullptr; }
};
static_assert(__builtin_offsetof(UnkMoveStates_l54d16c, states) == 0x2d18, "layout");

struct UnkEnemyMovement_l54d16c {
    u8 pad_0x0[0x118];
    f32 speed;  // 0x118
    u8 pad_0x11c[0x17a0 - 0x11c];
    u8 event[0x10];  // 0x17a0

    // The event of the state the movement is in, or null outside of it.
    UnkUnit1444_Event* ActiveEvent() {
        return fn_71010cc3a4(this) == 4 ? reinterpret_cast<UnkUnit1444_Event*>(event) : nullptr;
    }
};

struct UnkActor_l54d16c {
    u8 pad_0x0[0x38];
    u8 transform[0xc];  // 0x38
    f32 x;              // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x150];
    UnkLife_l54d16c* life;  // 0x1b8
    u8 pad_0x1c0[0x38];
    UnkPlace_l54d16c* place;                     // 0x1f8
    UnkTargetMovement_l54d16c* target_movement;  // 0x200
    UnkMoveStates_l54d16c* states;               // 0x208
    u8 pad_0x210[0x8];
    UnkEnemyMovement_l54d16c* movement;  // 0x218
    UnkAnimationComponent* animation;    // 0x220
    u8 pad_0x228[0x38];
    void* grab;  // 0x260
    u8 pad_0x268[0x38];
    UnkCollisionContainer* collision;  // 0x2a0

    CVector3D GetPosition() const {
        CVector3D p;
        p.x = x;
        p.y = y;
        p.z = z;
        return p;
    }
    // Whether it stands in a cell of a tunnel.
    bool IsInTunnel() const {
        UnkNavMeshCell* cell;
        return place && (cell = place->GetCell()) && fn_71002b005c(cell);
    }
};
static_assert(__builtin_offsetof(UnkActor_l54d16c, life) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkActor_l54d16c, collision) == 0x2a0, "layout");

struct UnkCollider_l54d16c {
    void** vtable;

    bool IsEnabled() { return reinterpret_cast<bool (*)(UnkCollider_l54d16c*)>(vtable[0x58 / 8])(this); }
};

struct UnkTunables_l54d16c {
    u8 pad_0x0[0x39];
    bool shows_marker;  // 0x39
    u8 pad_0x3a[0x8c - 0x3a];
    bool slow_in_tunnel_alerted;  // 0x8c
    bool slow_in_tunnel;          // 0x8d
    u8 pad_0x8e[0xa4 - 0x8e];
    f32 field_0xa4;
};

struct UnkContext_l54d16c {
    void** vtable;

    UnkTunables_l54d16c* Tunables() {
        return reinterpret_cast<UnkTunables_l54d16c* (*)(UnkContext_l54d16c*)>(vtable[0xd8 / 8])(this);
    }
};

// The E.M.M.I.s' tunables (g_tunable_emmy_ai_component), as far as they are read here.
struct UnkEmmyTunables_l54d16c {
    u8 pad_0x0[0x68];
    f32 tunnel_rate_alerted;  // 0x68
    f32 tunnel_rate;          // 0x6c
    f32 tunnel_rate_other;    // 0x70
    u8 pad_0x74[0xe0 - 0x74];
    f32 grab_camera_time;   // 0xe0
    f32 grab_camera_delay;  // 0xe4
};

struct UnkPlayRates_l54d16c {
    u8 pad_0x0[0x94];
    f32 field_0x94;
};

struct UnkZones_l54d16c {
    base::global::CRntVector<UnkZone_l54d16c*> zones;  // 0x0
    base::global::CRntVector<UnkNavGroup_l54d16c*> groups;  // 0x28
    f32 field_0x50;
    u8 pad_0x54[4];
    bool target_slides;  // 0x58
    s32 slide_count;     // 0x5c
};
static_assert(__builtin_offsetof(UnkZones_l54d16c, slide_count) == 0x5c, "layout");

struct UnkRange_l54d16c {
    f32 radius;
    u8 pad_0x4[0x6c];
};

struct UnkCentral_l54d16c {
    u8 pad_0x0[0x10];
    UnkNamedList_7100772cb0* unit;  // 0x10
};

struct UnkCentralLink_l54d16c {
    UnkCentral_l54d16c* holder;
    UnkNamedList_7100772cb0* Get() const { return holder ? holder->unit : nullptr; }
};

struct UnkSightedRef_l54d16c {
    void* vtable;
    u8 pad_0x8[8];
    void* object;  // 0x10
};

// What the E.M.M.I. saw last: the object, when, where and in which cell.
struct UnkSighting_l54d16c {
    UnkSightedRef_l54d16c* object;  // 0x0
    u32 field_0x8;
    u32 cell;             // 0xc
    CVector2D position;   // 0x10
    u8 pad_0x18[2];
    bool new_cell;        // 0x1a

    void* Get() const { return object ? object->object : nullptr; }
};

// A point of the plane at the given depth.
inline void PlacePoint(CVector3D* out, const CVector2D& point, f32 z) {
    out->x = point.x;
    out->y = point.y;
    out->z = z;
}

// Puts the marker in front of the point.
inline void PlaceMarker(UnkSceneObject* marker, const CVector2D& point) {
    CVector3D position;
    PlacePoint(&position, point, 50.0f);
    fn_7100149460(marker, reinterpret_cast<const base::math::Vector3*>(&position));
}

// The place it goes to: the position, the cell and the cell it started from.
struct UnkGoal_l54d16c {
    CVector3D position;  // 0x0
    u32 cell;            // 0xc
    u8 pad_0x10[4];
    u32 start_cell;  // 0x14
};

// Whether the value lies within the margin of the centre.
inline bool IsNear(f32 value, f32 centre, f32 margin) { return value - margin <= centre && value + margin >= centre; }

inline f32 SignOf(f32 value) { return static_cast<f32>((value > 0.0f) - (value < 0.0f)); }

inline f32 BlendOf(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    const f32 rest = (1.0f - t) * from;
    return to * t + rest;
}

// A value that follows its target over a fifth of a second.
struct UnkFollow_l54d16c {
    f32 field_0x0;
    f32 start;
    f32 value;
    f32 target;
    f32 time;

    void SetTarget(f32 v) {
        if (!IsNear(v, target, 0.001f)) {
            target = v;
            time = 0.0f;
            start = value;
        }
    }
    void Update(f32 dt) {
        time += dt;
        if (!IsNear(value, target, 0.001f))
            value = BlendOf(start, target, 1.0f - (0.2f - time) / 0.2f);
    }
};

struct UnkCellSet_l54d16c {
    void* vtable;
    u8 pad_0x8[0x54];
    u32 count;  // 0x5c
};

struct UnkEmmyAI_l54d16c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor_l54d16c* actor;  // 0x30
    u8 pad_0x38[0x7];
    bool field_0x3f;
    u8 pad_0x40[0x149b0 - 0x40];
    UnkRange_l54d16c ranges[3];  // 0x149b0
    f32 field_0x14b00;
    u8 pad_0x14b04[0x14b40 - 0x14b04];
    UnkSighting_l54d16c sighting;  // 0x14b40
    u8 pad_0x14b60[0x14b80 - 0x14b60];
    bool chasing;           // 0x14b80
    UnkGoal_l54d16c goal;   // 0x14b84
    u8 pad_0x14b9c[0x14be0 - 0x14b9c];
    f32 field_0x14be0;
    u8 pad_0x14be4[4];
    UnkSceneObject* marker;  // 0x14be8
    u8 pad_0x14bf0[0x14c35 - 0x14bf0];
    bool reachable;  // 0x14c35
    f32 reachable_time;    // 0x14c38
    f32 unreachable_time;  // 0x14c3c
    u8 pad_0x14c40[0x27720 - 0x14c40];
    bool alerted;  // 0x27720
    u8 pad_0x27721[0x2934c - 0x27721];
    f32 cell_time;             // 0x2934c
    u8 field_0x29350[0xc8];    // 0x29350
    u8 tunnel_reasons[0x140];  // 0x29418
    UnkCentralLink_l54d16c central;  // 0x29558
    u8 field_0x29560[0xb0];
    u8 field_0x29610[0x29ee0 - 0x29610];
    UnkContext_l54d16c* context;  // 0x29ee0
    u8 pad_0x29ee8[8];
    u32 mode;  // 0x29ef0
    u8 pad_0x29ef4[4];
    f32 mode_time;  // 0x29ef8
    u8 pad_0x29efc[0x29f24 - 0x29efc];
    bool field_0x29f24;
    bool grabbing;       // 0x29f25
    bool staggering;     // 0x29f26
    f32 stagger_value;   // 0x29f28
    u32 stagger_kind;    // 0x29f2c
    u8 pad_0x29f30[0x2a1d0 - 0x29f30];
    u8 field_0x2a1d0[0x48];
    u8 field_0x2a218[0x38];
    f32 field_0x2a250;
    f32 grab_time;  // 0x2a254
    bool field_0x2a258;
    u8 pad_0x2a259[0x2a298 - 0x2a259];
    UnkCellSet_l54d16c blocked;  // 0x2a298
    u8 pad_0x2a2f8[0x2a368 - 0x2a2f8];
    bool target_in_range;  // 0x2a368
    f32 dying_time;        // 0x2a36c
    f32 look_distance;     // 0x2a370
    u8 pad_0x2a374[4];
    u8 field_0x2a378[0xd0];
    u8 field_0x2a448[0xb0];
    u8 grab_cameras[0x100];     // 0x2a4f8
    UnkFollow_l54d16c rate;     // 0x2a5f8
    u8 pad_0x2a60c[0x2a660 - 0x2a60c];
    UnkZones_l54d16c zones;  // 0x2a660

    void SetChasing(bool on) {
        if (chasing != on) {
            chasing = on;
            fn_7100552324(reinterpret_cast<UnkEmmyRelaxAI_b59*>(this));
        }
    }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, sighting) == 0x14b40, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, goal) == 0x14b84, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, marker) == 0x14be8, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, reachable_time) == 0x14c38, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, cell_time) == 0x2934c, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, central) == 0x29558, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, context) == 0x29ee0, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, stagger_value) == 0x29f28, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, field_0x2a250) == 0x2a250, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, blocked) == 0x2a298, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, field_0x2a448) == 0x2a448, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, rate) == 0x2a5f8, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54d16c, zones) == 0x2a660, "layout");

struct UnkGameManagerView_l54d16c {
    u8 pad_0x0[0x1f28];
    base::DeferredSet<base::DeferredCallback<u32>> on_emmy_near;  // 0x1f28
    u8 pad_after_near[0x1fa8 - 0x1f28 - sizeof(base::DeferredSet<base::DeferredCallback<u32>>)];
    base::DeferredSet<base::DeferredCallback<bool>> on_emmy_far;  // 0x1fa8
};

inline UnkNavMeshManager* NavManager_l54d16c() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

inline UnkManager_71726af468* AIManager_l54d16c() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

inline UnkActor_l54d16c* TargetOf(UnkActor_l54d16c* actor) {
    return reinterpret_cast<UnkActor_l54d16c*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(actor)));
}

// Whether the actor stands in the shape the linked object is.
inline UnkLogicShape_A5_b68* ShapeOf(UnkLinked_l54d16c* linked) {
    return reinterpret_cast<UnkLogicShape_A5_b68*>(fn_710028aca8(linked));
}
inline bool IsInShape(UnkLogicShape_A5_b68* shape, const UnkActor_l54d16c* actor) {
    return CLogicShapeComponent_TestObjectPositionAgainstShape(shape,
                                                               reinterpret_cast<const UnkShapeObject_A5_b68*>(actor));
}

inline UnkActor_l54d16c* FindActor(UnkGameManager* manager, const CStrId& id, u32 kind_value) {
    u64 hash = id.data->Key();
    u32 kind = kind_value;
    return static_cast<UnkActor_l54d16c*>(fn_7100deba8c(manager, &hash, &kind));
}

inline UnkCollider_l54d16c* FindCollider(UnkCollisionContainer* collision, const CStrId& name) {
    return reinterpret_cast<UnkCollider_l54d16c*>(fn_71008640a4(collision, &name));
}

inline const UnkEmmyTunables_l54d16c& EmmyTunables() {
    return reinterpret_cast<const UnkEmmyTunables_l54d16c&>(g_tunable_emmy_ai_component);
}

// Marks or clears the group's marks and hands each to the mesh's group.
static inline void SetMarks(UnkEmmyAI_l54d16c* self, UnkNavGroup_l54d16c* group, bool on) {
    UnkNavMark_l54d16c* end = group->marks.data + group->marks.count;
    for (UnkNavMark_l54d16c* mark = group->marks.data; mark != end; ++mark) {
        mark->set = on;
        auto* info =
            reinterpret_cast<UnkNavGroupName_l54d16c*>(fn_710110c3d8(reinterpret_cast<UnkNavComponent*>(self)));
        if (!info)
            continue;
        if (void* tracker = fn_7100ec13cc(NavManager_l54d16c(), &info->name)) {
            if (on)
                fn_71002b1c7c(static_cast<UnkObjectTracker*>(tracker), reinterpret_cast<u64>(mark));
            else
                fn_71002b1de0(tracker, mark);
        }
    }
}

// Sets the marks of the groups whose shape the E.M.M.I. stands in and clears the others'.
static inline void UpdateNavGroups(UnkEmmyAI_l54d16c* self) {
    UnkNavGroup_l54d16c** end = self->zones.groups.data + self->zones.groups.count;
    for (UnkNavGroup_l54d16c** it = self->zones.groups.data; it != end; ++it) {
        bool inside = false;
        if ((*it)->shape.Get()) {
            if (UnkLogicShape_A5_b68* shape = ShapeOf((*it)->shape.Get()))
                inside = IsInShape(shape, self->actor);
        }
        if (inside) {
            if (!(*it)->dirty) {
                (*it)->dirty = true;
                SetMarks(self, *it, true);
            }
        } else if ((*it)->dirty) {
            (*it)->dirty = false;
            SetMarks(self, *it, false);
        }
    }
}

// While the target hangs from an edge, collects the sides of the mesh that face the way the edge does.
static inline void CollectBlockedSides(UnkEmmyAI_l54d16c* self) {
    if (fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self)))
        return;
    UnkActor_l54d16c* target = TargetOf(self->actor);
    if (!target)
        return;
    UnkNavMesh* mesh = NavManager_l54d16c()->navmesh;
    if (!mesh)
        return;
    UnkMoveStates_l54d16c* states = target->states;
    if (!states)
        return;
    UnkMoveState_l54d16c* state = states->Find(fn_71009a60fc());
    if (states->current != state || !state)
        return;
    const UnkVec2Result normal = fn_7100125e78(&state->edge);
    CVector2D centre;
    {
        const CVector3D position = target->GetPosition();
        fn_710007b430(&centre, &position);
    }
    centre.x -= normal.x * 50.0f;
    centre.y -= normal.y * 50.0f;
    UnkNavBox_l54d16c box;
    box.min = CVector2D{centre.x - 120.0f, centre.y - 120.0f};
    box.max = CVector2D{centre.x + 120.0f, centre.y + 120.0f};
    base::UnkCountedArray<u16, 1024> cells;
    cells.count = 0;
    fn_710027a92c(mesh, reinterpret_cast<const UnkNavMeshBox*>(&box), 1, 0, 1,
                  reinterpret_cast<UnkNavMeshIdList<1024>*>(&cells));
    for (u16 id : cells) {
        UnkNavMeshCell* cell = fn_710027a33c(mesh, id);
        for (u8 side = 0; side < cell->field_0x10; ++side) {
            UnkNavMeshSideSegment segment;
            segment.start.x = 0.0f;
            segment.start.y = 0.0f;
            segment.end.x = 0.0f;
            segment.end.y = 0.0f;
            segment.field_0x10 = -1.0f;
            fn_71002afea8(cell, &side, &segment);
            const UnkVec2Result facing = fn_7100125e78(reinterpret_cast<const UnkSegment2D*>(&segment));
            if (normal.x * facing.x + normal.y * facing.y > 0.9f)
                fn_71002b26fc(reinterpret_cast<UnkHashTable*>(&self->blocked), id, side);
        }
    }
}

struct UnkCircle_l54d16c : UnkLavaDropsShape_A2_b71 {
    UnkCircle_l54d16c(const CVector3D& centre, f32 radius) : UnkLavaDropsShape_A2_b71(&centre, radius) {}
};

// The range of the state the E.M.M.I. is in.
static inline f32 RangeOf(UnkEmmyAI_l54d16c* self) {
    if (fn_710054ad2c(reinterpret_cast<UnkEmmyAIView*>(self)))
        return self->ranges[0].radius;
    if (fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self)))
        return self->field_0x14b00;
    if (fn_710054aecc(reinterpret_cast<UnkEmmyAI2_b62a3*>(self)))
        return self->ranges[1].radius;
    if (fn_7100543b30(reinterpret_cast<UnkEmmyAIView*>(self)))
        return self->ranges[2].radius;
    return 0.0f;
}

// Tells the game when the target enters or leaves the range the E.M.M.I. has in its state.
static inline void UpdateTargetInRange(UnkEmmyAI_l54d16c* self) {
    if (!TargetOf(self->actor))
        return;
    UnkActor_l54d16c* target = TargetOf(self->actor);
    void* body = target && target->target_movement
                     ? fn_71010d7a6c(reinterpret_cast<UnkPlayerMovementCache*>(target->target_movement))
                     : nullptr;
    UnkCircle_l54d16c circle(self->actor->GetPosition(), RangeOf(self));
    const bool in_range = fn_7100d57ca0(&circle, circle.body, body, nullptr, 0);
    if (in_range != self->target_in_range) {
        self->target_in_range = in_range;
        UnkGameManagerView_l54d16c* manager = reinterpret_cast<UnkGameManagerView_l54d16c*>(g_unk_7101d47310);
        if (in_range) {
            const u32 value = 0;
            fn_7100566480(&manager->on_emmy_near, &value);
        } else {
            const bool value = true;
            fn_71000303c0(&manager->on_emmy_far, &value);
        }
    }
}

inline PropertyBag* ParametersOf(UnkAnimationComponent* animation) {
    return reinterpret_cast<PropertyBag*>(reinterpret_cast<char*>(animation) + 0x80);
}

// Moves the look distance towards the target's and sets the play rate that goes with it.
static inline void UpdateLookDistance(UnkEmmyAI_l54d16c* self, UnkAnimationComponent* animation, f32 dt) {
    f32 play_rate;
    f32 distance = -1.0f;
    if (fn_7100550644(self, &distance, false)) {
        const f32 wanted = !(distance <= 200.0f) ? (!(distance >= 400.0f) ? distance : 400.0f) : 200.0f;
        const f32 current = self->look_distance;
        if (wanted != current && self->actor->movement && self->actor->movement->speed > 10.0f) {
            const f32 step = dt * 100.0f;
            if (wanted > current) {
                const f32 next = step + current;
                self->look_distance = wanted < next ? wanted : next;
            } else {
                const f32 next = current - step;
                self->look_distance = wanted > next ? wanted : next;
            }
        }
        fn_710033187c(ParametersOf(animation), g_unk_71726e2008, self->look_distance);
        play_rate = (self->look_distance - 200.0f) / (200.0f - 400.0f) * (1.54f - 1.0f) + 1.54f;
    } else {
        self->look_distance = 200.0f;
        fn_710033187c(ParametersOf(animation), g_unk_71726e2008, 200.0f);
        play_rate = 1.54f;
    }
    reinterpret_cast<UnkPlayRates_l54d16c&>(g_tunable_char_class_tweak_play_rate_track).field_0x94 = play_rate;
}

// The rate the E.M.M.I. passes a tunnel at.
static inline f32 TunnelRate(UnkEmmyAI_l54d16c* self) {
    const bool alerted = self->alerted;
    UnkTunables_l54d16c* tunables = self->context->Tunables();
    if (alerted)
        return tunables->slow_in_tunnel_alerted ? EmmyTunables().tunnel_rate_alerted : 1.0f;
    if (!tunables->slow_in_tunnel)
        return 1.0f;
    if (self->mode)
        return EmmyTunables().tunnel_rate_other;
    return EmmyTunables().tunnel_rate;
}

// CAnimationComponent_SendActionToTrack with both flag sets by value, as this unit calls it (UnkSendAction, its
// inline form, lays the two copies out differently).
bool SendActionToTrack_l54d16c(void* target, u64 id, u64 track, UnkFlags_7101176ea8 flags, const ActionBlendTime& blend,
                               const AnimTimeRef& start, UnkFlags_7101176ea8 layers)
    asm("_Z37CAnimationComponent_SendActionToTrackPvmmPN4base10reflection16UnkReflTypeIdArgEPKvS5_S3_");

void fn_710054d16c(UnkEmmyAI_l54d16c* self, f32 dt) {
    if (self->dying_time > 0.0f) {
        self->actor->life->vf_0x180(false, true);
        return;
    }
    // Open the zones the target enters and close those it leaves.
    auto* mesh = reinterpret_cast<UnkNavMeshView_l54d16c*>(NavManager_l54d16c()->navmesh);
    UnkActor_l54d16c* visitor;
    if (mesh && (visitor = TargetOf(self->actor))) {
        UnkZone_l54d16c** end = self->zones.zones.data + self->zones.zones.count;
        for (UnkZone_l54d16c** it = self->zones.zones.data; it != end; ++it) {
            if (!*it)
                continue;
            bool inside = false;
            if ((*it)->entry.Get()) {
                if (UnkLogicShape_A5_b68* shape = ShapeOf((*it)->entry.Get()))
                    inside = IsInShape(shape, visitor);
            }
            if ((*it)->exit.Get() && (inside || !(*it)->entry.Get())) {
                if (UnkLogicShape_A5_b68* shape = ShapeOf((*it)->exit.Get()))
                    inside = IsInShape(shape, self->actor);
            }
            if (inside == (*it)->active)
                continue;
            (*it)->active = inside;
            if (auto* info = reinterpret_cast<UnkNavGroupName_l54d16c*>(
                    fn_710110c3d8(reinterpret_cast<UnkNavComponent*>(self)))) {
                if (void* group = fn_7100ec1344(NavManager_l54d16c(), &info->name)) {
                    UnkZone_l54d16c* zone = *it;
                    UnkLink_l54d16c* edges_end = zone->edges.data + zone->edges.count;
                    for (UnkLink_l54d16c* edge = zone->edges.data; edge != edges_end; ++edge) {
                        if (!edge->Get())
                            continue;
                        UnkNavEntry_l54d16c* entry = mesh->edges.Get(edge->Get()->key);
                        if (!entry)
                            continue;
                        if (!(*it)->active)
                            fn_71002885e8(group, reinterpret_cast<const UnkArray_0x4*>(entry));
                        else
                            fn_7100288904(group, reinterpret_cast<const UnkArray_0x4*>(entry));
                    }
                }
            }
            if (self->central.Get()) {
                UnkZone_l54d16c* zone = *it;
                CStrId* doors_end = zone->doors.data + zone->doors.count;
                for (CStrId* door = zone->doors.data; door != doors_end; ++door) {
                    if (UnkNamedEntry_7100772cb0* entry = fn_7100772cb0(self->central.Get(), door)) {
                        if ((*it)->active)
                            fn_710110f744(self, reinterpret_cast<char*>(entry) + 0x58);
                        else
                            fn_710110f8ac(self, reinterpret_cast<char*>(entry) + 0x58);
                    }
                }
            }
        }
    }
    UpdateNavGroups(self);

    self->zones.field_0x50 = 1.0f;
    const f32 step = dt / fn_7100d7ce40(reinterpret_cast<UnkFactorEntity*>(self->actor));
    fn_7100030e08(reinterpret_cast<UnkTimedValues_l030e08*>(self->field_0x29560), step);
    fn_7100030e08(reinterpret_cast<UnkTimedValues_l030e08*>(self->field_0x29610), step);
    fn_7100030e08(reinterpret_cast<UnkTimedValues_l030e08*>(self->field_0x2a448), step);
    fn_710002fb80(self->grab_cameras, step);
    fn_710002fb80(self->field_0x2a378, step);
    fn_71005416bc(reinterpret_cast<UnkStepper*>(self), false);

    UnkAnimationComponent* animation = self->actor->animation;
    if (animation) {
        const CStrId* id;
        if (self->actor->IsInTunnel()) {
            static CStrId s_relax("tunnelrelax", true);
            id = &s_relax;
        } else {
            id = &GameManagerIdTable().field_0x1d78;
        }
        fn_710117a110(reinterpret_cast<UnkMovementTarget_c4*>(animation), id);
    }

    fn_71002b2638(&self->blocked);
    CollectBlockedSides(self);
    if (self->blocked.count != 0)
        fn_710110f744(self, &self->blocked);
    else
        fn_710110f8ac(self, &self->blocked);
    if (self->reachable) {
        self->reachable_time += dt;
        self->unreachable_time = 0.0f;
    } else {
        self->reachable_time = 0.0f;
        self->unreachable_time += dt;
    }

    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    if (self->actor->life->state == 2)
        return;
    if (self->field_0x2a258 && self->actor->movement && fn_71010cc3a4(self->actor->movement) == 1)
        self->field_0x2a258 = !fn_710054ead0(reinterpret_cast<UnkEmmyAI_b0193*>(self));
    self->field_0x2a250 += dt;
    fn_71005006c0(reinterpret_cast<UnkUnit794_A3_b70*>(self->field_0x2a1d0), step);
    fn_71004f37bc(reinterpret_cast<UnkMarkerUpdater_4f37bc*>(self->field_0x2a218), step);
    fn_710054b5f4(reinterpret_cast<UnkEmmyAI_l54b5f4*>(self), dt);
    if (self->staggering) {
        UnkEnemyMovement_l54d16c* movement = self->actor->movement;
        if (fn_71010cc3a4(movement) == 1 && !fn_71010cab0c(movement) && self->actor->grab &&
            !fn_710113d83c(self->actor->grab) && !self->actor->IsInTunnel())
            fn_710054efb0(reinterpret_cast<UnkEmmyMsgAI_A3_b64*>(self), self->stagger_kind, self->stagger_value);
    }
    fn_710054f8e8(self);
    if (self->actor->life && self->actor->life->state == 2)
        return;

    if (fn_710002fb70(self->tunnel_reasons)) {
        bool counts = animation && !fn_710117b348(animation, fn_7100c16f08());
        if (UnkActor_l54d16c* target = TargetOf(self->actor)) {
            const bool sliding = target->states && target->states->current && target->states->current->id == 3;
            if (sliding && !self->zones.target_slides)
                self->zones.slide_count++;
            self->zones.target_slides = sliding;
            if (counts) {
                // Not while the target is close by and heads away from the E.M.M.I.
                UnkCollider_l54d16c* left = FindCollider(self->actor->collision, g_unk_71726e1f70[0]);
                UnkCollider_l54d16c* right = FindCollider(self->actor->collision, g_unk_71726e1f70[2]);
                if (!left->IsEnabled() && !right->IsEnabled() && self->field_0x3f) {
                    UnkTargetMovement_l54d16c* movement = target->target_movement;
                    if (movement && movement->steered) {
                        const bool moves = !IsNear(movement->speed, 0.0f, 0.1f);
                        if (moves || !(!sliding || self->zones.slide_count > 5)) {
                            const f32 heading =
                                moves ? movement->heading
                                      : fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(target->transform))
                                            .m[2];
                            const f32 offset = self->actor->x - target->x;
                            if (SignOf(heading) == SignOf(offset)) {
                                if (fabsf(self->actor->x - target->x) <= 800.0f)
                                    counts = false;
                            }
                        }
                    }
                }
            }
        }
        if (counts)
            fn_710002fb80(self->tunnel_reasons, step);
    }
    fn_7100540ad4(reinterpret_cast<UnkEmmyAI_l540ad4*>(self));
    if (self->field_0x14be0 > 0.0f)
        self->field_0x14be0 -= dt;
    fn_71005479a0(reinterpret_cast<UnkEmmyRelaxAI_b59*>(self));

    if (self->marker) {
        bool shown = false;
        if (self->context->Tunables()->shows_marker && self->sighting.field_0x8 &&
            fn_7100543b30(reinterpret_cast<UnkEmmyAIView*>(self))) {
            PlaceMarker(self->marker, self->sighting.position);
            shown = true;
        }
        fn_7100149490(self->marker, shown);
    }
    self->cell_time -= dt;
    if (self->cell_time <= 0.0f) {
        self->cell_time = 1.0f;
        fn_71005455e8(reinterpret_cast<UnkEmmyAI_b0193*>(self));
    }
    fn_710002fb80(self->field_0x29350, step);
    if (self->mode == 0 && self->mode_time <= self->context->Tunables()->field_0xa4)
        self->mode_time += dt;
    fn_710054fa58(reinterpret_cast<UnkEmmyAI_l54fa58*>(self), dt);
    fn_710054fcd4(reinterpret_cast<UnkEmmyAI_l54fcd4*>(self));

    if (self->grabbing) {
        const f32 before = self->grab_time;
        self->grab_time = before + dt;
        const f32 start = EmmyTunables().grab_camera_time;
        if (before <= start && self->grab_time > start) {
            // Look at the grab's camera.
            if (!fn_7100daaba0(AIManager_l54d16c(), 0, CStrId(g_unk_71726e2090))) {
                if (FindActor(g_unk_7101d47310, g_unk_71726e2090, g_unk_71727bebb8)) {
                    fn_7100544a34(reinterpret_cast<UnkEmmyActor_b55*>(self), g_unk_71726df1a0, true);
                    fn_710002fe64(reinterpret_cast<UnkGuiKeyList*>(self->grab_cameras), &g_unk_71726e2090, 2.0f);
                }
            }
        } else if (before <= start + EmmyTunables().grab_camera_delay &&
                   self->grab_time > start + EmmyTunables().grab_camera_delay) {
            // Go after the target from the camera's place.
            if (!fn_7100daaba0(AIManager_l54d16c(), 0, CStrId(g_unk_71726e2090))) {
                if (UnkActor_l54d16c* camera =
                        FindActor(g_unk_7101d47310, g_unk_71726e2090, g_unk_71727bebb8)) {
                    if (self->actor->movement && fn_71010cc3a4(self->actor->movement) == 4)
                        fn_7100974798(self->actor->movement->ActiveEvent(), 1);
                    if (animation) {
                        const u64 track = 0xf4061ff25a2163d6;
                        if (fn_7101177cac(animation, track)->data->Key() == 0xf0e082adc1d2d252)
                            SendActionToTrack_l54d16c(animation, 0x29d177fc6246ffa0, track, 0, g_action_blend_time_default,
                                                      g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
                        else
                            SendActionToTrack_l54d16c(animation, 0x6a2bf80d81ddbd22, track, 0, g_action_blend_time_default,
                                                      g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
                    }
                    self->field_0x29f24 = false;
                    fn_7100daa638(AIManager_l54d16c(), CStrId(g_unk_71726e2090), 0, camera->GetPosition());
                    UnkActor_l54d16c* target = TargetOf(self->actor);
                    if (!fn_710054782c(reinterpret_cast<UnkEmmyRelaxAI_b59*>(self))) {
                        fn_7100546a30(reinterpret_cast<UnkEmmyRelaxAI_b59*>(self), 1,
                                      reinterpret_cast<UnkActor*>(target), nullptr);
                        if (self->sighting.Get()) {
                            PlacePoint(&self->goal.position, self->sighting.position, 0.0f);
                            self->goal.cell = self->sighting.cell;
                            if (self->sighting.new_cell)
                                self->goal.start_cell = self->sighting.cell;
                            self->SetChasing(true);
                        }
                        fn_71005479a0(reinterpret_cast<UnkEmmyRelaxAI_b59*>(self));
                    }
                    fn_710002fe64(reinterpret_cast<UnkGuiKeyList*>(self->grab_cameras), &g_unk_71726e2090, 1.5f);
                }
            }
        }
    }
    UpdateTargetInRange(self);
    if (animation)
        UpdateLookDistance(self, animation, dt);
    f32 rate = 1.0f;
    if (fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self)) &&
        fn_710117b348(animation, fn_7100c18648()))
        rate = TunnelRate(self);
    self->rate.SetTarget(rate);
    self->rate.Update(dt);
}
