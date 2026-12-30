// behaviortree::CEmmySearchingAction's unit (tools/tu_map.py unit 805): the action's step. Watches for the player,
// then, by the AI's target state, runs the search, leaves the action, or goes to the point the AI remembers and
// starts the search there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CEnemyMovement.h"
#include "game/CGrabComponent.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkActorPosition.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkEmmySearchCallback_b0068.h"
#include "game/UnkGameManager.h"
#include "game/UnkNavMeshPath.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU376.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "game/behaviortree/CEmmyPatrolAction.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/UnkChargeComponent.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkEmmySearchingAction_b0068;
struct UnkEmmySearchingAction_A3_b67;
struct UnkEmmySearchingAction_l518684;
struct UnkEmmySearchingAction_l518abc;
struct UnkEmmySearchingAction_l519048;
bool CEmmySearchingAction_ShouldDeferSearchStart(UnkEmmySearchingAction_A3_b67* self);
void CEmmySearchingAction_TryStartSearch(UnkEmmySearchingAction_b0068* self, bool flag);
void fn_710051857c(UnkEmmySearchingAction_b0068* self);
void fn_7100518684(UnkEmmySearchingAction_l518684* self);
void fn_7100518abc(UnkEmmySearchingAction_l518abc* self);
void fn_7100519048(UnkEmmySearchingAction_l519048* self);
struct UnkEmmySearchingAction_l5193a0;
s32 fn_71005193a0(UnkEmmySearchingAction_l5193a0* self, bool wait, u32 index);
void fn_710051d460(void* context);

struct UnkEmmyAI2_b62a3;
struct UnkEmmyAI_l54a798;
struct UnkEmmyNearAI_A3_b64;
struct UnkSelf_54b2b0;
struct UnkPulse_7100572908;
struct UnkBvhCollider;
struct UnkWatch_b0258w;
struct UnkWatchArg_b0258w;
bool fn_710054aa5c(UnkEmmyAI2_b62a3* self);
f32 fn_710054bc28(UnkEmmyAI2_b62a3* self);
bool fn_710054a798(UnkEmmyAI_l54a798* self, f32 radius);
bool fn_710054b06c(UnkEmmyNearAI_A3_b64* self, const CVector2D* point, f32 radius);
bool fn_710054b120(UnkSelf_54b2b0* self, void* a1);
bool fn_710054abf4(void*);
struct UnkEmmyAI_l515904;
bool fn_710054b200(UnkEmmyAI_l515904* ai, const base::math::CVector2D* position);
void fn_71005472d0(UnkEmmyAI_l515904* ai);
void fn_710055152c(void* ai);
void fn_71005553a8(char* self, bool refresh);
bool fn_7100572908(UnkPulse_7100572908* self, UnkBvhCollider* collider, const bool* check);
bool fn_7100573a60(UnkWatch_b0258w* self, UnkWatchArg_b0258w* arg, f32 a, f32 b);

struct UnkNavComponent_b66a4;
struct UnkNavPath_b66a4;
struct UnkNavMeshPath_A2_b69;
struct UnkNavMeshPoints_ovb0095;
struct UnkTable_518ef4;
UnkNavPath_b66a4* fn_71006f4e78(UnkNavComponent_b66a4* self);
bool fn_71002ae0f0(UnkNavMeshPath_A2_b69* self);
void fn_7100518ef4(UnkTable_518ef4* self, const UnkTable_518ef4* other);
void fn_71002ac36c(UnkNavMeshPoints_ovb0095* self);
void fn_71002ac2f4(void* point);

extern UnkPropertyName g_unk_71726df1b8;
extern void* g_unk_7101a25b60[];

// An object by its virtual table alone.
struct UnkObject_l517604 {
    void** vtable;

    const CClass* GetClass() { return reinterpret_cast<const CClass* (*)(UnkObject_l517604*)>(vtable[0])(this); }
};

// The object as `T` when it is of the class `Type` answers, or null.
template <const CClass* (*Type)(), class T>
inline T* CastTo_l517604(T* object) {
    if (object && !fn_710009d50c(object->GetClass(), Type()))
        object = nullptr;
    return object;
}

// A place on the navigation mesh: a cell and its side.
struct UnkCellSide_l517604 {
    u16 cell;
    u8 side;
};

// What the movement heads for.
struct UnkMoveTarget_l517604 {
    u8 pad_0x0[0x2];
    s16 field_0x2;
    u8 pad_0x4[0x1a];
    s16 field_0x1e;
    u8 pad_0x20[0x2c];
    bool field_0x4c;
    u8 pad_0x4d[0x33];
    UnkCellSide_l517604* cells;  // 0x80
    u32 cell_count;              // 0x88
    u8 pad_0x8c[0x74];

    UnkMoveTarget_l517604() { fn_71002b57bc(Object()); }
    ~UnkMoveTarget_l517604() { fn_71002b6094(Object()); }
    void Assign(const UnkObject_0x100* other) { fn_71002b5c90(Object(), other); }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }

    bool Contains(u16 cell, u8 side) const {
        for (const UnkCellSide_l517604* it = cells; it != cells + cell_count; ++it) {
            if (it->cell == cell && it->side == side)
                return true;
        }
        return false;
    }
};
static_assert(sizeof(UnkMoveTarget_l517604) == 0x100, "layout");

struct UnkMovement_l517604 {
    u8 pad_0x0[0x1870];
    UnkObject_0x100 target;  // 0x1870
    bool has_target;         // 0x1970
};

// A point of a path, as it stands in the path's table (4-byte aligned).
struct __attribute__((packed)) UnkPathRecord_l517604 {
    void** vtable;
    u16 cell;  // 0x8
    u8 side;   // 0xa
    u8 pad_0xb;
    CVector3D point;  // 0xc
    u8 field_0x18[sizeof(UnkObject_0x100)];
    u16 field_0x118;
    u8 pad_0x11a[6];
};

// A copy of one.
struct UnkPathPoint_l517604 {
    void** vtable;
    u16 cell;  // 0x8
    u8 side;   // 0xa
    CVector3D point;  // 0xc
    alignas(8) u8 field_0x18[sizeof(UnkObject_0x100)];
    u16 field_0x118;

    explicit UnkPathPoint_l517604(const UnkPathRecord_l517604& other) {
        vtable = g_unk_7101a21120 + 2;
        u16 other_cell = other.cell;
        side = other.side;
        cell = other_cell;
        point.x = other.point.x;
        point.y = other.point.y;
        point.z = other.point.z;
        fn_71002b58c0(reinterpret_cast<UnkObject_0x100*>(field_0x18),
                      reinterpret_cast<const UnkObject_0x100*>(other.field_0x18));
        field_0x118 = other.field_0x118;
    }
    ~UnkPathPoint_l517604() { fn_71002ac2f4(this); }
};

// The table of a path's points.
struct __attribute__((packed)) UnkPathTable_l517604 {
    void** vtable;
    u32 count;
    UnkPathRecord_l517604 records[250];
    u8 field_0x1194c[0x24];
};

// A copy of one.
struct UnkPathPoints_l517604 {
    alignas(8) UnkPathTable_l517604 table;

    explicit UnkPathPoints_l517604(const UnkPathTable_l517604& other) {
        fn_7100518ef4(reinterpret_cast<UnkTable_518ef4*>(&table), reinterpret_cast<const UnkTable_518ef4*>(&other));
    }
    ~UnkPathPoints_l517604() { fn_71002ac36c(reinterpret_cast<UnkNavMeshPoints_ovb0095*>(&table)); }
};

// navmesh::SNavMeshPath, as far as it is read here.
struct UnkPath_l517604 : UnkObject_l517604 {
    u8 pad_0x8[0x8];
    UnkPathTable_l517604 points;  // 0x10

    bool vf_0x20() { return reinterpret_cast<bool (*)(UnkPath_l517604*)>(vtable[0x20 / 8])(this); }
};

// What the AI knows of its target.
struct UnkEmmyTarget_l517604 {
    u32 state;      // 0: none, search; 1 and 2: a point to go to
    f32 time;       // 0x4
    CVector2D pos;  // 0x8
    u8 pad_0x10[0x2];
    bool field_0x12;
    bool field_0x13;
    u8 pad_0x14[0x4c];
    CVector3D point;  // 0x60
};

struct UnkEmmyAI_l517604 : UnkObject_l517604 {
    u8 pad_0x8[0x1258];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x14780 - 0x1350];
    u8 sight[0x2e0];               // 0x14780
    u8 pulse[0xe8];                // 0x14a60
    UnkEmmyTarget_l517604 target;  // 0x14b48
    u8 pad_0x14bb4[0x14c3c - 0x14bb4];
    f32 field_0x14c3c;
    u8 pad_0x14c40[0x27720 - 0x14c40];
    bool field_0x27720;
    u8 pad_0x27721[0x29418 - 0x27721];
    u8 timer[0x29eec - 0x29418];  // 0x29418
    u32 field_0x29eec;
    u8 pad_0x29ef0[0x34];
    bool busy;  // 0x29f24
    bool field_0x29f25;
    bool locked;  // 0x29f26

    void vf_0x7c8(bool value) { reinterpret_cast<void (*)(UnkEmmyAI_l517604*, bool)>(vtable[0x7c8 / 8])(this, value); }
    bool vf_0x7d8() { return reinterpret_cast<bool (*)(UnkEmmyAI_l517604*)>(vtable[0x7d8 / 8])(this); }
    bool IsHeld() { return field_0x29f25 || vf_0x7d8(); }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l517604, target) == 0x14b48, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l517604, field_0x14c3c) == 0x14c3c, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l517604, busy) == 0x29f24, "layout");

// The E.M.M.I. tunables, as far as read here.
struct UnkSearchTunable_l517604 {
    u8 pad_0x0[0x60];
    f32 field_0x60;
};

// The frame timer, as far as read here.
struct UnkFrameTimer_l517604 {
    u8 pad_0x0[0x2c];
    f32 delta;  // 0x2c
};

// The action as its members are used here.
struct UnkSearchingAction_l517604 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x10];
    u64 animation;         // 0x30
    u64 second_animation;  // 0x38
    u8 link[0x18];         // 0x40
    UnkWeakRef ref;        // 0x58
    f32 time;              // 0x60
    bool noticed;          // 0x64
    u8 pad_0x65[0x3];
    u8 path[0x12a89];      // 0x68
    bool waiting;          // 0x12af1
    bool searching;        // 0x12af2
    u8 pad_0x12af3[0x5];
    u8 nodes[0x10];  // 0x12af8
    u32 node_count;  // 0x12b08
    u8 pad_0x12b0c[0x24];
    s32 result;    // 0x12b30
    bool sees;     // 0x12b34
    bool pending;  // 0x12b35

    UnkEmmySearchingAction_b0068* Action() { return reinterpret_cast<UnkEmmySearchingAction_b0068*>(this); }
};
static_assert(__builtin_offsetof(UnkSearchingAction_l517604, waiting) == 0x12af1, "layout");
static_assert(__builtin_offsetof(UnkSearchingAction_l517604, result) == 0x12b30, "layout");

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPointTarget_l517604 {
    void** vtable;
    CVector3D point;
};

struct UnkGotoParams_l517604 {
    void** vtable;
    u8 field_0x8[13];
    u8 pad_0x15[0x3];
    f32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    void* context;            // 0x20
    void (*callback)(void*);  // 0x28
    bool has_callback;        // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    u8 pad_0x38[0x4];
    bool field_0x3c;
    bool field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48;
    u64 field_0x50;
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    bool field_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool field_0x88;

    UnkGotoParams_l517604() {
        __builtin_memset(field_0x8, 0, 13);
        has_callback = false;
        context = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        value = base::reflection::refl_EmptyValue();
        field_0x48 = 0;
        field_0x50 = 0;
        field_0x58 = false;
        field_0x88 = false;
        field_0x34 = 1;
        field_0x18 = 1.0f;
        field_0x1c = true;
    }
    ~UnkGotoParams_l517604() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    // Stores the object as the value: in place when the value already holds a compatible type.
    void SetValue(const CType* type, const void* object) {
        const CType* current = value.type;
        if (current && value.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&value, type, object);
        } else {
            fn_71000a1c60(&value);
            fn_71000a18d4(&value, type, object, false);
        }
    }
};

// What the track plays: its name's id is at +0x38.
struct UnkTrackEntry_l517604 {
    u8 pad_0x0[0x38];
    base::global::StringPoolEntry* name;  // 0x38
};

inline u64 PlayedAction_l517604(UnkAnimationComponent* animation) {
    return static_cast<UnkTrackEntry_l517604*>(fn_7101177d2c(animation, 0xf4061ff25a2163d6))->name->Key();
}

// Forgets the animation once it is no longer played, and stops listening to the animation component.
inline void DropFinished_l517604(UnkSearchingAction_l517604* self, UnkAnimationComponent* animation, u64* id) {
    if (*id == ~0ull || fn_710117ae38(animation, *id, false))
        return;
    *id = ~0ull;
    if (WeakHandle* handle = self->ref.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->link);
        ResetRef(&self->ref.handle);
    }
}

inline CVector3D PositionOf_l517604(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

inline f32 Square_l517604(f32 value) { return value * value; }

template <class T>
inline f32 DistanceSquared_l517604(const T& a, const CVector3D& b) {
    return Square_l517604(a.x - b.x) + Square_l517604(a.y - b.y) + Square_l517604(a.z - b.z);
}

// Reads a flag of the blackboard's section.
inline void ReadFlag_l517604(CBlackboard* blackboard, UnkPropertyName* name, bool* out) {
    if (CBlackboard::CSection* section = fn_7101047270(blackboard, g_unk_71726b7cb8))
        fn_710006d11c(section, reinterpret_cast<const CStrId*>(name), out);
}

// Sets a value of the blackboard's section, unless the blackboard is locked.
template <class T>
inline void WriteValue_l517604(CBlackboard* blackboard, UnkPropertyName* name, const T& value) {
    CBlackboard::CSection* section = fn_71010472e0(blackboard, g_unk_71726b7cb8);
    if (section && !blackboard->field_0xe8) {
        UnkTypedValue typed;
        typed.type = base::reflection::ValueType<T>();
        typed.value = const_cast<T*>(&value);
        fn_7100332c80(section, name, &typed);
    }
}

// Whether the actor's CEmmyMovement is in mode 1 and no grab is being played.
inline bool CanPlay_l517604(const UnkActor* actor, UnkAnimationComponent* animation) {
    UnkObject_l517604* movement = static_cast<UnkObject_l517604*>(actor->field_0x1f0);
    return movement && fn_710009d50c(movement->GetClass(), fn_710057134c()) && fn_71010cc3a4(movement) == 1 &&
           !fn_710117b348(animation, fn_7100cfe868());
}

// The navigation-mesh path the actor's navigation follows, or null.
inline UnkPath_l517604* PathOf_l517604(const UnkActor* actor) {
    if (!actor->field_0x298)
        return nullptr;
    UnkPath_l517604* path = reinterpret_cast<UnkPath_l517604*>(
        fn_71006f4e78(static_cast<UnkNavComponent_b66a4*>(actor->field_0x298)));
    if (path && fn_710009d50c(path->GetClass(), fn_71002acd74()))
        return path;
    return nullptr;
}

// Whether the movement lets the search begin.
static bool CanLeavePath_l517604(const UnkSearchingAction_l517604* self) {
    bool can_leave = true;
    UnkPath_l517604* path = PathOf_l517604(self->actor);
    if (path && path->vf_0x20() && fn_71002ae0f0(reinterpret_cast<UnkNavMeshPath_A2_b69*>(path))) {
        if (UnkMovement_l517604* movement = static_cast<UnkMovement_l517604*>(self->actor->field_0x218)) {
            if (fn_71010cc3a4(movement) != 4) {
                can_leave = false;
            } else {
                UnkMoveTarget_l517604 goal;
                if (movement->has_target)
                    goal.Assign(&movement->target);
                if (goal.field_0x2 == -1 || goal.field_0x1e == -1 || !goal.field_0x4c)
                    can_leave = false;
            }
        }
    }
    return can_leave;
}

// Whether the AI's part at +0x14780 finds the target, near or far.
static bool SeesTarget_l517604(UnkEmmyAI_l517604* ai, void* collider) {
    bool can_see = fn_710054abf4(ai);
    if (!collider || !can_see)
        return false;
    return (fn_710054aa5c(reinterpret_cast<UnkEmmyAI2_b62a3*>(ai)) &&
            fn_7100573a60(reinterpret_cast<UnkWatch_b0258w*>(ai->sight), static_cast<UnkWatchArg_b0258w*>(collider),
                          1.0f, -1.0f)) ||
           (fn_710054aa5c(reinterpret_cast<UnkEmmyAI2_b62a3*>(ai)) &&
            fn_7100573a60(reinterpret_cast<UnkWatch_b0258w*>(ai->sight), static_cast<UnkWatchArg_b0258w*>(collider),
                          0.5f, 220.0f));
}

// Whether the action may begin its search where it is.
static bool CanBegin_l517604(const UnkSearchingAction_l517604* self, UnkEmmyAI_l517604* ai) {
    if (self->searching)
        return false;
    void* grab = self->actor->field_0x260;
    if (fn_710002fb70(ai->timer) || ai->locked || self->noticed || (grab && fn_710113d83c(grab)))
        return false;
    return CanLeavePath_l517604(self);
}

// CLEANUP(steering): fixed-store: the order of the request's vtable and member stores (UnkGotoParams_l517604)
s32 fn_7100517604(UnkSearchingAction_l517604* self, f32 dt) {
    self->noticed = false;
    UnkEmmyAI_l517604* ai = CastTo_l517604<fn_710053b934>(static_cast<UnkEmmyAI_l517604*>(self->actor->field_0x240));
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->actor->field_0x220);
    if (ai->field_0x14c3c >
            reinterpret_cast<const UnkSearchTunable_l517604*>(&g_tunable_emmy_ai_component)->field_0x60 &&
        ai->target.state != 0 &&
        !CEmmySearchingAction_ShouldDeferSearchStart(reinterpret_cast<UnkEmmySearchingAction_A3_b67*>(self))) {
        fn_7100541de4(reinterpret_cast<UnkEmmyActor_b55*>(ai));
        fn_710051857c(self->Action());
    }
    DropFinished_l517604(self, animation, &self->animation);
    DropFinished_l517604(self, animation, &self->second_animation);

    const bool saw = self->sees;
    if (UnkActor* target = fn_7100d7c990(self->actor)) {
        void* collider = fn_710054abc4(reinterpret_cast<char*>(ai), target);
        if (collider) {
            if (!ai->IsHeld() && fn_710054b120(reinterpret_cast<UnkSelf_54b2b0*>(ai), collider)) {
                self->sees = true;
                self->noticed = true;
                self->waiting = false;
                fn_71005553a8(reinterpret_cast<char*>(ai), true);
                CVector2D at;
                {
                    CVector3D position = PositionOf_l517604(target);
                    fn_710007b430(&at, &position);
                }
                fn_7100547428(reinterpret_cast<UnkEmmyActor_b55*>(ai),
                              fn_710054b200(reinterpret_cast<UnkEmmyAI_l515904*>(ai), &at) ? 2 : 1, target, false);
                fn_71005472d0(reinterpret_cast<UnkEmmyAI_l515904*>(ai));
            } else {
                bool check = false;
                if (fn_710054aa5c(reinterpret_cast<UnkEmmyAI2_b62a3*>(ai)) &&
                    fn_7100572908(reinterpret_cast<UnkPulse_7100572908*>(ai->pulse),
                                  static_cast<UnkBvhCollider*>(collider), &check)) {
                    if (fn_710054a798(reinterpret_cast<UnkEmmyAI_l54a798*>(ai),
                                      fn_710054bc28(reinterpret_cast<UnkEmmyAI2_b62a3*>(ai)))) {
                        self->noticed = true;
                        self->waiting = false;
                        fn_71005553a8(reinterpret_cast<char*>(ai), true);
                        self->sees = true;
                        fn_7100547428(reinterpret_cast<UnkEmmyActor_b55*>(ai), 1, target, false);
                    }
                } else {
                    self->sees = false;
                }
            }
        }
        if (self->sees && saw != true && ai->field_0x27720 && ai->field_0x29eec == 0)
            fn_710055152c(ai);

        switch (ai->target.state) {
        case 2:
            if (!ai->IsHeld()) {
                fn_71002adc8c(self->path);
                self->searching = false;
                if (self->animation != ~0ull || self->second_animation != ~0ull)
                    return 5;
                bool first = false;
                ReadFlag_l517604(&ai->blackboard, &g_unk_71726df1a8, &first);
                bool second = false;
                ReadFlag_l517604(&ai->blackboard, &g_unk_71726df1b8, &second);
                if (first)
                    WriteValue_l517604(&ai->blackboard, &g_unk_71726debd8,
                                       *reinterpret_cast<const CStrId*>(g_unk_71726ded60));
                else if (second)
                    WriteValue_l517604(&ai->blackboard, &g_unk_71726debd8, g_empty_str_id);
                else
                    WriteValue_l517604(&ai->blackboard, &g_unk_71726debd8,
                                       *reinterpret_cast<const CStrId*>(g_unk_71726df1a0));
                fn_7100544a34(reinterpret_cast<UnkEmmyActor_b55*>(ai), g_unk_71726debd0, true);
                return 5;
            }
            // Held: as with a point to go to.
        case 1: {
            fn_71002adc8c(self->path);
            self->searching = false;
            bool first = false;
            bool second = false;
            if (!fn_710002fb70(ai->timer) && !ai->locked && self->actor->field_0x218 &&
                !fn_71010cab0c(self->actor->field_0x218)) {
                ReadFlag_l517604(&ai->blackboard, &g_unk_71726df1a8, &first);
                ReadFlag_l517604(&ai->blackboard, &g_unk_71726df1b8, &second);
            }
            if (first) {
                if (CanPlay_l517604(self->actor, animation)) {
                    fn_7100518684(reinterpret_cast<UnkEmmySearchingAction_l518684*>(self));
                    WriteValue_l517604(&ai->blackboard, &g_unk_71726df1a8, false);
                }
            } else if (second) {
                if (CanPlay_l517604(self->actor, animation)) {
                    fn_7100518abc(reinterpret_cast<UnkEmmySearchingAction_l518abc*>(self));
                    WriteValue_l517604(&ai->blackboard, &g_unk_71726df1b8, false);
                }
            } else if (self->animation == ~0ull && self->second_animation == ~0ull) {
                const CVector3D& place = ai->target.point;
                if (!ai->busy) {
                    // Arrived near the point, at the end of the path, or on the way to its last cell with the target
                    // far from where it was.
                    s32 arrived = 0;
                    if (ai->target.time < reinterpret_cast<const UnkFrameTimer_l517604*>(g_unk_7101d47328)->delta ||
                        ai->IsHeld()) {
                        CVector2D point;
                        fn_710007b430(&point, &place);
                        if (fn_710054b06c(reinterpret_cast<UnkEmmyNearAI_A3_b64*>(ai), &point, 100.0f))
                            arrived = 1;
                    }
                    UnkPath_l517604* path;
                    if (arrived == 0 && (path = PathOf_l517604(self->actor)) && path->vf_0x20()) {
                        UnkPathPoints_l517604 points(path->points);
                        if (points.table.count != 0) {
                            UnkPathPoint_l517604 last(points.table.records[points.table.count - 1]);
                            if (DistanceSquared_l517604(fn_7100d7b7a8(self->actor), last.point) <= 100.0f) {
                                arrived = 1;
                            } else {
                                UnkMovement_l517604* movement =
                                    static_cast<UnkMovement_l517604*>(self->actor->field_0x218);
                                if (fn_71010cc3a4(movement) == 4) {
                                    UnkMoveTarget_l517604 goal;
                                    if (movement->has_target)
                                        goal.Assign(&movement->target);
                                    if (movement->has_target && goal.field_0x2 != -1 && goal.field_0x1e != -1 &&
                                        !fn_7100df5740(g_unk_7101d47310)) {
                                        f32 moved;
                                        {
                                            CVector2D at;
                                            CVector3D position = PositionOf_l517604(target);
                                            fn_710007b430(&at, &position);
                                            f32 fx = ai->target.pos.x - at.x;
                                            f32 fy = ai->target.pos.y - at.y;
                                            moved = fx * fx + fy * fy;
                                        }
                                        if (moved > 10000.0f)
                                            arrived = goal.Contains(last.cell, last.side) ? 1 : 0;
                                    }
                                }
                            }
                        }
                    }
                    if (arrived == 1 && !SeesTarget_l517604(ai, collider) && CanBegin_l517604(self, ai)) {
                        fn_7100519048(reinterpret_cast<UnkEmmySearchingAction_l519048*>(self));
                        break;
                    }
                }
                // Sends the AI's navigation to the point; the search begins there.
                if (PlayedAction_l517604(animation) == 0x7a4ea211f0e3ce50 ||
                    PlayedAction_l517604(animation) == 0x0318db99da3da690 ||
                    PlayedAction_l517604(animation) == 0x33723105a0f4830b)
                    ai->vf_0x7c8(true);
                UnkNavigation* navigation = ai ? fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai)) : nullptr;
                if (navigation) {
                    UnkGotoParams_l517604 params;
                    UnkPointTarget_l517604 goal;
                    goal.vtable = g_unk_7101a25b60 + 2;
                    goal.point.x = place.x;
                    goal.point.y = place.y;
                    goal.point.z = place.z;
                    params.field_0x88 = true;
                    params.SetValue(fn_7100701c54(), &goal);
                    params.field_0x3d = true;
                    params.field_0x3e = true;
                    params.field_0x3f = true;
                    params.field_0x40 = true;
                    params.field_0x69 = ai->target.field_0x12 && ai->target.field_0x13;
                    params.field_0x6a = true;
                    params.context = self;
                    params.callback = fn_710051d460;
                    params.has_callback = true;
                    fn_71006f4b0c(navigation, &params, 1);
                }
            }
            break;
        }
        case 0: {
            UnkEmmyAI_l517604* owner_ai = static_cast<UnkEmmyAI_l517604*>(self->actor->field_0x240);
            if (owner_ai && fn_710009d50c(owner_ai->GetClass(), fn_710053b934()) && self->node_count) {
                UnkEmmySearchCallback_b0068 a = {self->Action(), fn_710051d694};
                UnkEmmySearchCallback_b0068 b = {self->Action(), fn_710051d698};
                fn_7100556c00(reinterpret_cast<UnkEmmyAI_b0068*>(owner_ai), self->pending, &a, &b, 0, self->nodes,
                              UnkEmmySearchCallback_b0068{nullptr, nullptr});
                self->pending = false;
            }
            break;
        }
        }
    }

    if (self->waiting &&
        !CEmmySearchingAction_ShouldDeferSearchStart(reinterpret_cast<UnkEmmySearchingAction_A3_b67*>(self))) {
        CEmmySearchingAction_TryStartSearch(self->Action(), false);
        self->waiting = false;
    }
    if (self->result == 2 && fn_71010cc3a4(self->actor->field_0x218) != 4)
        self->result = fn_71005193a0(reinterpret_cast<UnkEmmySearchingAction_l5193a0*>(self), true, 0);
    self->time += dt;
    return 2;
}
