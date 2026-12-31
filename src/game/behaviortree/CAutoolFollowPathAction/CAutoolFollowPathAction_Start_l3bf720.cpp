// behaviortree::CAutoolFollowPathAction's unit (tools/tu_map.py unit 568): the start. After the base start it
// hands the Autool's navigation a follow-path request (kind 2) for the path of the AI's state: from the state's
// node, or the one nearest to the owner (or the one after it, when that lies further ahead), in the state's
// direction, or towards the node when it has none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/SLogicPathNode.h"
#include "game/UnkFollowPathRequest.h"
#include "game/UnkMinimapPathPoint.h"
#include "game/UnkPart48.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/UnkHeldRef_l5a5b98.h"
#include "game_s2/UnkItem50.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkPathShapes;
void fn_7101059fec(UnkPathShapes* self, const CVector3D* p, s32* shape, s32* segment, f32* t, f32* distance);
struct UnkNavSelf_b0129;
struct UnkNavPath_b0129;
u32 fn_71006f5104(UnkNavSelf_b0129* self, UnkNavPath_b0129* path);
u32 fn_71003c03c8(char* p0, char* p1);
u32 fn_71003c0404(char* p0, char* p1);

extern base::reflection::UnkTunable g_tunable_char_class_autool_ai_component;

// CTunableCharClassAutoolAIComponent's speed limit (+0x3c).
struct UnkAutoolPathTunable_l3bf720 {
    u8 pad_0x0[0x3c];
    f32 speed_limit;  // 0x3c
};

// A navigation request (CFlyingFollowPathAction's kind, vtable g_unk_7101a264d0).
struct UnkFollowPathRequest_l3bf720 {
    void* vtable;
    UnkRequestVector field_0x8;
    UnkRequestValue<f32> speed;  // 0x18
    UnkRequestCallback callback;  // 0x20
    bool has_callback;  // 0x30
    u32 kind;  // 0x34
    UnkRequestPath path;  // 0x38
    UnkRequestValue<u32> path_index;  // 0x44
    UnkRequestValue<f32> field_0x4c;
    UnkRequestValue<f32> hare_distance;  // 0x54
    UnkRequestValue<f32> acceleration;  // 0x5c
    UnkRequestValue<f32> field_0x64;
    UnkRequestValue<f32> field_0x6c;
    UnkRequestValue<f32> field_0x74;
    UnkRequestVector direction;  // 0x7c
    f32 field_0x8c;
    bool field_0x90;
    UnkRequestValue<bool> field_0x91;
    UnkRequestValue<bool> field_0x93;
    s32 node;  // 0x98
    bool has_node;  // 0x9c
    UnkRequestValue<bool> field_0x9d;
    bool field_0x9f;  // whether it is set is the first slot's flag
    UnkRequestSlot field_0xa0[2];
    UnkRequestBytes list;  // 0xd0
    u32 field_0xe8;
    bool field_0xec;
    u32 field_0xf0;
    base::IAllocator* allocator;  // 0xf8
    bool field_0x100;
    UnkRequestValue<bool> field_0x101;
    UnkRequestValue<bool> field_0x103;
    UnkRequestValue<bool> field_0x105;

    UnkFollowPathRequest_l3bf720() {
        speed.has = false;
        field_0x8.Clear();
        callback.Clear();
        has_callback = false;
        vtable = g_unk_7101a264d0 + 0x10;
        path.has = false;
        path_index.has = false;
        field_0x4c.has = false;
        hare_distance.has = false;
        acceleration.has = false;
        field_0x64.has = false;
        field_0x6c.has = false;
        field_0x74.has = false;
        field_0x90 = false;
        field_0x91.has = false;
        field_0x93.has = false;
        has_node = false;
        field_0x9d.has = false;
        field_0xa0[0].Clear();
        field_0xa0[1].Clear();
        list.Clear();
        direction.Clear();
        field_0xe8 = 10;
        field_0xec = true;
        field_0xf0 = 15;
        allocator = GetDefaultAllocator();
        field_0x100 = false;
        field_0x101.has = false;
        field_0x103.has = false;
        field_0x105.has = false;
    }

    ~UnkFollowPathRequest_l3bf720() {
        vtable = g_unk_7101a264d0 + 0x10;
        if (list.data) {
            list.size = 0;
            allocator->Free(list.data);
            list.capacity = 0;
        }
    }
};

// A point of a path (0x20 bytes, polymorphic).
struct UnkPathNode_l3bf720 {
    virtual void vf_0x0();
    virtual ~UnkPathNode_l3bf720();
    virtual const Vector3& Position();
    u8 pad_0x8[0x18];
};

// A copy of a path item that frees its points when it goes.
struct UnkPathCopy_l3bf720 {
    void** vtable;
    UnkSub field_0x8;
    u8 field_0x30;
    u8 pad_0x31[3];
    u64_a4 field_0x34;
    u64_a4 field_0x3c;
    u64_a4 field_0x44;

    explicit UnkPathCopy_l3bf720(const UnkItem& other) {
        vtable = g_unk_7101cac938 + 2;
        fn_71003c00b0(&field_0x8, &other.field_0x8);
        field_0x30 = other.field_0x30;
        field_0x34 = 0;
        field_0x3c = 0;
        field_0x44 = 0;
    }
    ~UnkPathCopy_l3bf720() {
        vtable = g_unk_7101cac938 + 2;
        Points().Free();
    }

    base::global::CRntVector<UnkPathNode_l3bf720>& Points() {
        return *reinterpret_cast<base::global::CRntVector<UnkPathNode_l3bf720>*>(&field_0x8);
    }
};

// A copy of a list of points, freed when it goes.
struct UnkPointList_l3bf720 {
    void* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkPointList_l3bf720(const UnkPointList_l3bf720& other) {
        fn_71000cbae4(reinterpret_cast<UnkPart48*>(this), reinterpret_cast<const UnkPart48*>(&other));
    }
    ~UnkPointList_l3bf720() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

struct UnkPathOwner_l3bf720 {
    u8 pad_0x0[0x30];
    u8 path[0x10];  // 0x30
    UnkItem* item;  // 0x40
};

// The AI's path state.
struct UnkAutoolPathState_l3bf720 {
    s32 node;           // 0x0
    Vector3 direction;  // 0x4
    u8 pad_0x10[0x88 - 0x10];
    WeakHandle* path;  // 0x88
    u8 pad_0x90[0xb8 - 0x90];
    UnkPointList_l3bf720 list;  // 0xb8
    u8 pad_0xe0[0x108 - 0xb8 - sizeof(UnkPointList_l3bf720)];
    f32 speed;              // 0x108
};

struct UnkAutoolAI_l3bf720 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x13b8 - 0x18];
    u32 path_index;  // 0x13b8
    u8 pad_0x13bc[0x14678 - 0x13bc];
    UnkAutoolPathState_l3bf720 state;  // 0x14678
};
static_assert(__builtin_offsetof(UnkAutoolAI_l3bf720, state) == 0x14678, "layout");

struct UnkAutoolOwner_l3bf720 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x240 - 0x94];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x50];
    void* navigation;  // 0x298
};
static_assert(__builtin_offsetof(UnkAutoolOwner_l3bf720, navigation) == 0x298, "layout");

struct UnkAutoolFollowPath_l3bf720 {
    u8 pad_0x0[0x18];
    UnkAutoolOwner_l3bf720* owner;  // 0x18
};

static inline bool Near_l3bf720(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

// The third column of the owner's matrix: the way it faces.
static inline Vector3 Forward_l3bf720(const Matrix44& matrix) {
    return Vector3(matrix.m[2], matrix.m[6], matrix.m[10]);
}

static inline void FindNearest_l3bf720(UnkPathShapes* shapes, const Vector3& position, s32* shape, s32* segment, f32* t,
                                       f32* distance) {
    fn_7101059fec(shapes, reinterpret_cast<const CVector3D*>(&position), shape, segment, t, distance);
}

static inline void SetList_l3bf720(UnkFollowPathRequest_l3bf720* request, UnkPointList_l3bf720 list) {
    fn_71000cbcf0(reinterpret_cast<UnkCopiedVector<UnkThreeWords>*>(&request->list.data),
                  reinterpret_cast<const UnkCopiedVector<UnkThreeWords>*>(&list));
    request->field_0x100 = true;
}

// CLEANUP(steering): barrier: keeps the address of the owner member in a register across the calls
void fn_71003bf720(UnkAutoolFollowPath_l3bf720* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    ReflectedObject* component = self->owner->ai;
    if (!component)
        return;
    bool is_autool = fn_710009d50c(component->refl_GetDynamicClass(), fn_71003c2a94());
    auto* ai = static_cast<UnkAutoolAI_l3bf720*>(is_autool ? component : nullptr);
    if (!is_autool)
        return;
    void* navigation = self->owner->navigation;
    if (!navigation)
        return;

    UnkAutoolPathState_l3bf720* state = &ai->state;
    UnkFollowPathRequest_l3bf720 request;
    request.kind = 2;
    UnkWeakTarget* target = nullptr;
    {
        UnkHeldRef_l5a5b98 held(state->path);
        if (held.handle)
            target = held.handle->target;
    }
    UnkPathOwner_l3bf720* path = nullptr;
    if (target)
        path = reinterpret_cast<UnkPathOwner_l3bf720*>(target);
    if (!target || !path)
        return;

    UnkPathCopy_l3bf720 copy(*path->item);
    // Keeps the owner member's address a value of its own across the calls.
    asm("" : : "r"(&self->owner));
    s32 node = state->node;
    if (node == -1) {
        auto* shapes = reinterpret_cast<UnkPathShapes*>(path->path);
        node = fn_71006f5104(static_cast<UnkNavSelf_b0129*>(navigation), reinterpret_cast<UnkNavPath_b0129*>(path));
        s32 segment;
        s32 shape;
        f32 t;
        f32 distance;
        FindNearest_l3bf720(shapes, self->owner->xform.GetTranslation(), &shape, &segment, &t, &distance);
        UnkMinimapPathPoint nearest = fn_71010596ac(&copy, segment, t);
        if (DistanceSq(self->owner->xform.GetTranslation(), reinterpret_cast<const Vector3&>(nearest.v)) < 400.0f) {
            node = segment;
            u32 next = segment + 1;
            Vector3 toNode = copy.Points()[node].Position() - self->owner->xform.GetTranslation();
            Vector3 toNext = copy.Points()[next].Position() - self->owner->xform.GetTranslation();
            Vector3 forward = Forward_l3bf720(self->owner->xform.GetMatrix());
            f32 nodeAhead = Dot(forward, Normalized(toNode));
            f32 nextAhead = Dot(forward, Normalized(toNext));
            if (Near_l3bf720(nextAhead, nodeAhead) ? LengthSq(toNext) < LengthSq(toNode) : nextAhead > nodeAhead) {
                node = next;
                request.node = node;
                request.has_node = true;
            }
        }
    }
    if (node != -1) {
        request.node = node;
        request.has_node = true;
    }

    Vector3 forward = Forward_l3bf720(self->owner->xform.GetMatrix());
    Vector3 direction = state->direction;
    bool given = UNK_CHANGED(direction.x, 0.0f) || UNK_CHANGED(direction.y, 0.0f) || UNK_CHANGED(direction.z, 0.0f);
    if (!given) {
        direction = forward;
        if (node != -1)
            direction = copy.Points()[node].Position() - self->owner->xform.GetTranslation();
    }
    request.direction.Set(direction);
    request.path.Set(reinterpret_cast<u64>(path->path));
    request.path_index.Set(ai->path_index);
    request.speed.Set(state->speed);
    // The character class is checked but not used.
    if (ReflectedObject* char_class = ai->char_class)
        fn_710009d50c(char_class->refl_GetDynamicClass(), fn_71003c855c());
    request.field_0x4c.Set(reinterpret_cast<UnkAutoolPathTunable_l3bf720*>(&g_tunable_char_class_autool_ai_component)->speed_limit);
    SetList_l3bf720(&request, state->list);
    request.field_0x91.Set(false);
    request.field_0x93.Set(true);
    request.field_0x9d.Set(true);
    request.field_0xa0[0].field_0x8 = reinterpret_cast<u64>(ai);
    request.field_0xa0[0].field_0x10 = reinterpret_cast<u64>(fn_71003c03c8);
    request.field_0xa0[1].flag = true;
    request.field_0xa0[1].field_0x8 = reinterpret_cast<u64>(ai);
    request.field_0xa0[1].field_0x10 = reinterpret_cast<u64>(fn_71003c0404);
    request.list.flag = true;
    fn_71006f4b0c(navigation, &request, 1);
}
