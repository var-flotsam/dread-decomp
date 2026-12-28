// behaviortree::CGoToPointAction's unit: reads the action's target point and, unless the owner is there or already on
// its way, plans a path to it from where the owner stands and asks the navigation to follow it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkNavCallback.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshHits.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkPath442.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU357.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CGoToPointAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];
void fn_7100380a1c(void* self);

// A 2D point that is copied by components.
struct UnkGoToFlat_l37ff70 : CVector2D {
    explicit UnkGoToFlat_l37ff70(const CVector3D& v) { fn_710007b430(this, &v); }
    UnkGoToFlat_l37ff70(const UnkGoToFlat_l37ff70& other) {
        x = other.x;
        y = other.y;
    }
};

struct UnkGoToCharClass_l37ff70 {
    u8 pad_0x0[0xc5];
    bool field_0xc5;
};

struct UnkGoToAI_l37ff70 {
    u8 pad_0x0[0x68];
    u8 path[0x1610 - 0x68];                // 0x68, the path the movement follows
    UnkGoToCharClass_l37ff70* char_class;  // 0x1610
};

// The movement's place on its path (valid while its movement kind is 1).
struct UnkGoToPathState_l37ff70 {
    u8 pad_0x0[0x8c];
    CVector2D position;  // 0x8c
    u8 pad_0x94[0x8];
    u32 segment;  // 0x9c
};

struct UnkGoToMovement_l37ff70 {
    u8 pad_0x0[0x8e8];
    UnkGoToPathState_l37ff70 state;  // 0x8e8
};

// The source of the sides a path may end at.
struct UnkGoToSource_l37ff70 {
    void** vtable;
    u8 pad_0x8[0x8];
    u32 kind;  // 0x10

    void CollectHits(u32 flags, UnkNavMeshHits* hits) {
        reinterpret_cast<void (*)(UnkGoToSource_l37ff70*, u32, UnkNavMeshHits*)>(vtable[0x88 / 8])(this, flags, hits);
    }
};

struct UnkGoToNavSlot_l37ff70 {
    u8 pad_0x0[0x10];
    UnkGoToSource_l37ff70* source;  // 0x10
};

// The point the navigation goes to (CAIGotoPointNavigationState::STarget).
struct UnkGoToNavTarget_l37ff70 {
    void** vtable;

    Vector3 Position() const {
        return reinterpret_cast<Vector3 (*)(const UnkGoToNavTarget_l37ff70*)>(vtable[0x18 / 8])(this);
    }
};

struct UnkGoToNavRecord_l37ff70 {
    u8 pad_0x0[0x120];
    UnkReflValue target;  // 0x120

    const UnkGoToNavTarget_l37ff70* Target() {
        fn_710009d50c(target.type, reinterpret_cast<const CType*>(fn_71007019f0()));
        return base::reflection::refl_ArgValue<UnkGoToNavTarget_l37ff70>(&target);
    }
};

struct UnkGoToNavRecords_l37ff70 {
    UnkGoToNavSlot_l37ff70* current;   // 0x0
    UnkGoToNavRecord_l37ff70* record;  // 0x8
};

struct UnkGoToCallback_l37ff70 {
    void* context;
    void (*function)(void* context);

    UnkGoToCallback_l37ff70() : context(nullptr), function(nullptr) {}
};

struct UnkGoToPath_l37ff70 {
    u8 pad_0x0[0x8];
    bool found;  // 0x8
    u8 pad_0x9[0x12a88 - 0x9];
};

struct UnkGoToPointAction_l37ff70 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    u8 target_name[0x8];  // 0x30, where the blackboard holds the target
    bool field_0x38;
    u8 pad_0x39[0x3];
    Vector3 target;  // 0x3c
    bool reached;    // 0x48
    u8 pad_0x49[0x7];
    UnkGoToPath_l37ff70 path;           // 0x50
    UnkGoToCallback_l37ff70 on_arrival;  // 0x12ad8
    bool has_path;                      // 0x12ae8
    u8 pad_0x12ae9[0x3];
    f32 radius;  // 0x12aec
    u8 pad_0x12af0;
    bool field_0x12af1;
};
static_assert(__builtin_offsetof(UnkGoToPointAction_l37ff70, on_arrival) == 0x12ad8, "layout");
static_assert(__builtin_offsetof(UnkGoToPointAction_l37ff70, field_0x12af1) == 0x12af1, "layout");

// The navigation query this function fills (0x1b8 bytes).
struct UnkGoToNavQuery_l37ff70 {
    UnkNavCallback field_0x0;
    UnkNavCallback filter;
    UnkNavCallback field_0x20;
    UnkNavCallback field_0x30;
    UnkNavCallback verdict;
    u8 pad_0x50[0x10];
    u32 field_0x60;
    u8 pad_0x64[0x154];

    UnkGoToNavQuery_l37ff70() { fn_710028659c(Query()); }
    ~UnkGoToNavQuery_l37ff70() { fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(this)); }
    UnkNavQuery* Query() { return reinterpret_cast<UnkNavQuery*>(this); }
};
static_assert(sizeof(UnkGoToNavQuery_l37ff70) == 0x1b8, "layout");

// The sides the path may end at (up to 16).
struct UnkGoToNavHits_l37ff70 {
    UnkNavMeshHits hits;
    u8 items[0xc4];

    UnkGoToNavHits_l37ff70() { hits.count = 0; }
    ~UnkGoToNavHits_l37ff70() { hits.Clear(); }
};

struct UnkGoToSegmentEntry_l37ff70 {
    u16 cell;
    u8 side;
};

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkGoToPointTarget_l37ff70 {
    void** vtable;
    Vector3 point;

    explicit UnkGoToPointTarget_l37ff70(const Vector3& p) : vtable(g_unk_7101a25b60 + 2), point(p) {}
};

// A request's option: a value and whether it was given.
template <class T>
struct UnkGoToOption_l37ff70 {
    T value;
    bool set;

    void Clear() { set = false; }
};

struct UnkGoToDirection_l37ff70 {
    f32 x;
    f32 y;
    f32 z;

    void Clear() { x = y = z = 0.0f; }
};

struct UnkGoToTargetValue_l37ff70 : UnkReflValue {
    UnkGoToTargetValue_l37ff70() {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
    }

    // Stores the object as the value: in place when the value already holds a compatible type.
    void Store(const CType* new_type, const void* object) {
        const CType* current = type;
        if (current && by_reference == 0 &&
            (current == new_type ? new_type->m_copyAssign != nullptr : fn_710009d52c(new_type, current))) {
            fn_71000a1cc8(this, new_type, object);
        } else {
            fn_71000a1c60(this);
            fn_71000a18d4(this, new_type, object, false);
        }
    }
};

struct UnkGoToRequestBase_l37ff70 {
    void** vtable;
    UnkGoToOption_l37ff70<UnkGoToDirection_l37ff70> direction;  // 0x8
    UnkGoToOption_l37ff70<f32> speed;                           // 0x18
    UnkGoToCallback_l37ff70 callback;                           // 0x20
    bool has_callback;                                          // 0x30
    u32 kind;                                                   // 0x34

    explicit UnkGoToRequestBase_l37ff70(void** vtable_) {
        speed.Clear();
        direction.value.Clear();
        direction.Clear();
        callback = UnkGoToCallback_l37ff70();
        has_callback = false;
        vtable = vtable_;
    }
    void SetCallback(const UnkGoToCallback_l37ff70& callback_) {
        callback = callback_;
        has_callback = true;
    }
};

// The request to go to a point (kind 1).
struct UnkGoToRequest_l37ff70 : UnkGoToRequestBase_l37ff70 {
    f32 radius;
    bool has_radius;  // 0x3c
    bool field_0x3d;
    bool has_field_0x3d;
    bool field_0x3f;
    bool has_field_0x3f;
    UnkGoToCallback_l37ff70 field_0x48;
    bool has_field_0x48;  // 0x58
    u8 pad_0x59[0x7];
    const UnkGoToPath_l37ff70* path;  // 0x60
    bool has_path;                    // 0x68
    bool field_0x69;
    bool has_field_0x69;
    UnkGoToOption_l37ff70<UnkGoToTargetValue_l37ff70> target;  // 0x70

    UnkGoToRequest_l37ff70()
        : UnkGoToRequestBase_l37ff70(g_unk_7101a25b38 + 2), has_radius(false), has_field_0x3d(false),
          has_field_0x3f(false), has_field_0x48(false), has_path(false), has_field_0x69(false) {
        target.Clear();
        kind = 1;
    }
    ~UnkGoToRequest_l37ff70() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target.value);
    }
};
static_assert(sizeof(UnkGoToRequest_l37ff70) == 0x90, "UnkGoToRequest_l37ff70 layout");

static inline UnkNavMeshManager* NavManager_l37ff70() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

static inline CVector3D Position_l37ff70(const UnkActor* actor) {
    CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
    return v;
}

static inline UnkGoToAI_l37ff70* AI_l37ff70(const UnkActor* actor) {
    return static_cast<UnkGoToAI_l37ff70*>(actor->field_0x240);
}

static inline const CVector3D& Reflected_l37ff70(const Vector3& v) {
    return reinterpret_cast<const CVector3D&>(v);
}

// Points a callback at `function`, called with `context`.
template <class F>
static inline void Bind_l37ff70(UnkNavCallback& callback, void* context, F* function) {
    callback.ctx = context;
    reinterpret_cast<F*&>(callback.fn) = function;
}

// CLEANUP(steering): fixed-store: the absent callbacks are zeroed in two blocks
// Filters the query through the owner's AI component; without one the query has no callbacks.
static inline void BindFilters_l37ff70(UnkGoToNavQuery_l37ff70& query, void* component) {
    void* visit;
    void* accept;
    if (component) {
        Bind_l37ff70(query.filter, component, &fn_71003809ec);
        Bind_l37ff70(query.verdict, component, &fn_71003809f8);
        query.field_0x20.ctx = component;
        visit = reinterpret_cast<void*>(&fn_7100380a04);
        accept = reinterpret_cast<void*>(&fn_7100380a10);
    } else {
        __builtin_memset(&query.filter, 0, 24);  // and the context of the one after it
        __builtin_memset(&query.verdict, 0, 16);
        visit = nullptr;
        accept = nullptr;
    }
    query.field_0x20.fn = visit;
    query.field_0x30.ctx = component;
    query.field_0x30.fn = accept;
}

// Where the movement is on its path, while it follows one.
static inline UnkGoToPathState_l37ff70* PathState_l37ff70(UnkGoToMovement_l37ff70* movement) {
    if (fn_71010cc3a4(movement) == 1)
        return &movement->state;
    return nullptr;
}

// The navigation's goto state, when that is its current one.
static inline UnkGoToNavRecord_l37ff70* GotoRecord_l37ff70(const UnkNavigation* navigation) {
    if (!navigation)
        return nullptr;
    auto* records = static_cast<UnkGoToNavRecords_l37ff70*>(navigation->field_0xb0);
    if (records->current && records->current->source && records->current->source->kind == 1)
        return records->record;
    return nullptr;
}

// The point the navigation is going to.
struct UnkGoToGoal_l37ff70 {
    const Vector3& at;
    explicit UnkGoToGoal_l37ff70(const Vector3& v) : at(v) {}
    bool IsNear(const Vector3& point) const {
        return __builtin_fabsf(at.x - point.x) < 0.001f && __builtin_fabsf(at.y - point.y) < 0.001f &&
               __builtin_fabsf(at.z - point.z) < 0.001f;
    }
};

// CLEANUP(steering): fixed-store: inlines BindFilters_l37ff70
void fn_710037ff70(UnkGoToPointAction_l37ff70* self) {
    Vector3 point(0.0f, 0.0f, 0.0f);
    CBehavior_LoadVector3DValue(reinterpret_cast<UnkSelf*>(self), self->target_name,
                                reinterpret_cast<CVector3D*>(&point));
    UnkGoToAI_l37ff70* ai = AI_l37ff70(self->owner);
    UnkNavigation* navigation = ai ? fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai)) : nullptr;
    auto* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (animation && fn_710117b348(animation, fn_7100d2b3a8())) {
        self->has_path = false;
        return;
    }

    auto* movement = static_cast<UnkGoToMovement_l37ff70*>(self->owner->field_0x218);
    if (fn_71010cc3a4(movement) == 1) {
        CVector2D flat;
        fn_710007b430(&flat, &Reflected_l37ff70(point));
        f32 dx = flat.x - movement->state.position.x;
        f32 dy = flat.y - movement->state.position.y;
        if (dx * dx + dy * dy <= self->radius * self->radius) {
            self->reached = true;
            return;
        }
    } else {
        f32 distance = DistanceSq(Reflected_l37ff70(point), Position_l37ff70(self->owner));
        if (distance <= self->radius * self->radius) {
            self->reached = true;
            return;
        }
    }
    self->reached = false;

    UnkGoToNavRecord_l37ff70* record = GotoRecord_l37ff70(navigation);
    if (record && UnkGoToGoal_l37ff70(record->Target()->Position()).IsNear(point))
        return;
    self->target = point;
    UnkActor* owner = self->owner;
    if (!navigation || !owner)
        return;

    UnkGoToNavQuery_l37ff70 query;
    UnkGoToFlat_l37ff70 from(Position_l37ff70(self->owner));
    UnkGoToFlat_l37ff70 goal(Reflected_l37ff70(self->target));
    u32 kind = fn_71010cc3a4(self->owner->field_0x218);
    auto* mover = static_cast<UnkGoToMovement_l37ff70*>(self->owner->field_0x218);
    UnkGoToPathState_l37ff70* state = PathState_l37ff70(mover);
    if (kind == 3) {
        fn_7100286920(query.Query(), &from, 0xffff, 0xff);
        fn_7100286964(query.Query(), &goal, 0xffff, nullptr);
        InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query),
                              reinterpret_cast<UnkActor_7100286798*>(self->owner));
    } else if (state) {
        auto* entry = reinterpret_cast<const UnkGoToSegmentEntry_l37ff70*>(GetPathSegmentEntryOrFallback(
            reinterpret_cast<const UnkPath442*>(AI_l37ff70(self->owner)->path), state->segment));
        UnkGoToNavSlot_l37ff70* slot = static_cast<UnkGoToNavRecords_l37ff70*>(navigation->field_0xb0)->current;
        UnkGoToSource_l37ff70* source = slot ? slot->source : nullptr;
        const u16 cell = entry->cell;
        const u8 side = entry->side;
        from.x = state->position.x;
        from.y = state->position.y;
        InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query),
                              reinterpret_cast<UnkActor_7100286798*>(self->owner));
        fn_7100286920(query.Query(), &static_cast<const CVector2D&>(UnkGoToFlat_l37ff70(from)), cell, side);
        BindFilters_l37ff70(query, self->owner->field_0x240);
        UnkGoToNavHits_l37ff70 hits;
        source->CollectHits(query.field_0x60, &hits.hits);
        fn_7100286964(query.Query(), &static_cast<const CVector2D&>(UnkGoToFlat_l37ff70(goal)), 0xffff, &hits.hits);
    } else {
        self->has_path = false;
        return;
    }

    self->has_path = fn_7100ebfa6c(NavManager_l37ff70(), query.Query(), &self->path);
    if (self->has_path && self->path.found) {
        UnkGoToRequest_l37ff70 request;
        self->on_arrival.context = self;
        self->on_arrival.function = fn_7100380a1c;
        UnkGoToPointTarget_l37ff70 target(self->target);
        request.target.set = true;
        request.target.value.Store(fn_7100701c54(), &target);
        request.SetCallback(self->on_arrival);
        request.radius = self->radius;
        request.has_radius = true;
        request.field_0x69 = false;
        request.has_field_0x69 = true;
        request.field_0x3f = self->field_0x38;
        request.has_field_0x3f = true;
        request.path = &self->path;
        request.has_path = true;
        if (ai && ai->char_class) {
            request.field_0x3d = ai->char_class->field_0xc5;
            request.has_field_0x3d = true;
        }
        fn_71006f4b0c(navigation, &request, self->field_0x12af1);
    }
}
