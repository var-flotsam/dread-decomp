// CNailongAIComponent's unit (tools/tu_map.py unit 937): the component's start. After the base's it picks the kind
// from the model's skeleton, copies its bone ids, samples where the thorn bones point, starts the animations, draws
// the first wait and sets the model's colour.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include <new>

#include "base/CountedRef.h"
#include "base/UnkCloneRecords.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkMtx44_b46a2.h"
#include "game/UnkTU127.h"
#include "game/UnkTU253.h"
#include "game/behaviortree/CGoToWallFronPathAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::UnkVector4D;

struct UnkActor;
struct UnkNailongAI_A3_b75;
void fn_7100620ba0(UnkNailongAI_A3_b75* self);

// The skeleton's file: its name and a count of the reads.
struct UnkNailongSkeletonFile_l620064 {
    u8 pad_0x0[0x10];
    CRntString name;  // 0x10
    u8 pad_0x40[0x4];
    u32 reads;  // 0x44
};

struct UnkNailongSkeleton_l620064 {
    u8 pad_0x0[0x8];
    UnkNailongSkeletonFile_l620064* file;  // 0x8
    CStrId* bones;                         // 0x10
    u32 bone_count;                        // 0x18

    const CRntString& Name() {
        ++file->reads;
        return file->name;
    }
};

struct UnkNailongModel_l620064 {
    u8 pad_0x0[0x770];
    UnkNailongSkeleton_l620064** skeleton;  // 0x770
};

// A 2D vector copied component by component.
struct UnkThornVector_l620064 {
    f32 x;
    f32 y;

    UnkThornVector_l620064(const CVector2D& v) : x(v.x), y(v.y) {}
    UnkThornVector_l620064(const UnkThornVector_l620064& o) : x(o.x), y(o.y) {}
};

// Where a thorn bone starts and which way it points, in the plane.
struct UnkThornBone_l620064 {
    CStrId id;
    UnkThornVector_l620064 position;  // 0x8
    UnkThornVector_l620064 axis;      // 0x10

    UnkThornBone_l620064(const CVector2D& p, const CVector2D& a) : position(p), axis(a) {}
};

struct UnkThornBoneVec_l620064;
void fn_710062249c(UnkThornBoneVec_l620064* self, u32 capacity);

struct UnkThornBoneVec_l620064 {
    UnkThornBone_l620064* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    void Reserve(u32 n) { fn_710062249c(this, n); }
};

// Appends an id taken from `id`, growing by the step (without one a full array hangs, as in the original).
static inline void Append(base::UnkStrIdVec& ids, CStrId&& id) {
    u32 n = ids.count;
    u32 capacity = ids.capacity;
    if (capacity <= n && ids.step != 0)
        capacity = (n / ids.step + 1) * ids.step;
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    ids.Reserve(capacity);
    CStrId::MoveConstruct(&ids.data[ids.count], id);
    ++ids.count;
}

// The same for a thorn bone.
static inline void Append(UnkThornBoneVec_l620064& bones, UnkThornBone_l620064&& bone) {
    u32 n = bones.count;
    u32 capacity = bones.capacity;
    if (capacity <= n && bones.step != 0)
        capacity = (n / bones.step + 1) * bones.step;
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    bones.Reserve(capacity);
    UnkThornBone_l620064* slot = &bones.data[bones.count];
    CStrId::MoveConstruct(&slot->id, bone.id);
    new (&slot->position) UnkThornVector_l620064(bone.position);
    new (&slot->axis) UnkThornVector_l620064(bone.axis);
    ++bones.count;
}

// A handle to an actor, resolved from its reflected source on first use.
struct UnkNailongLink_l620064 {
    u8 pad_0x0[0x8];
    u8 source[0x28];
    u32 state;
    u32 pad_0x34;
    base::CountedRef handle;

    WeakHandle* Handle() {
        if (state == 1) {
            {
                UnkRefPtr fresh = fn_710023b580(source);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return reinterpret_cast<WeakHandle*>(handle.ptr);
    }

    UnkActor* Actor() {
        WeakHandle* h = Handle();
        return h ? reinterpret_cast<UnkActor*>(h->target) : nullptr;
    }
};
static_assert(sizeof(UnkNailongLink_l620064) == 0x40, "layout");

struct UnkNailongMesh_l620064 {
    u8 pad_0x0[0x138];
    void* target;  // 0x138
};

struct UnkNailongRender_l620064 {
    u8 pad_0x0[0x50];
    UnkNailongMesh_l620064* mesh;  // 0x50
};

// The attack's definitions, one per kind of enemy, each with the bounds of the wait.
struct UnkNailongDef_l620064 {
    u8 pad_0x0[0xf0];
    f32 min_wait;  // 0xf0
    f32 max_wait;  // 0xf4
};

struct UnkNailuggerDef_l620064 {
    u8 pad_0x0[0xec];
    f32 min_wait;  // 0xec
    f32 max_wait;  // 0xf0
};

struct UnkNailongAttack_l620064 {
    UnkNailongDef_l620064* nailong;  // 0x0
    u8 pad_0x8[0x90];
    UnkNailuggerDef_l620064* nailugger;  // 0x98
    u8 pad_0xa0[0x58];
    UnkNailongModel_l620064* model;  // 0xf8
    UnkNailongLink_l620064 link;     // 0x100
    u8 pad_0x140[0x8];
    WeakHandle* wall_path;  // 0x148
    s32 field_0x150;
    s32 side;  // 0x154
    s32 field_0x158;
};

static inline UnkMtx44_b46a2 Identity() {
    UnkMtx44_b46a2 mtx = {};
    mtx.m[15] = 1.0f;
    mtx.m[10] = 1.0f;
    mtx.m[5] = 1.0f;
    mtx.m[0] = 1.0f;
    return mtx;
}
static inline CVector3D Translation(const UnkMtx44_b46a2& m) { return {m.m[3], m.m[7], m.m[11]}; }
static inline CVector3D AxisX(const UnkMtx44_b46a2& m) { return {m.m[0], m.m[4], m.m[8]}; }

struct UnkNailongState_l620064 {
    base::UnkStrIdVec bones;              // 0x0
    UnkThornBoneVec_l620064 thorn_bones;  // 0x28
    base::UnkStrIdVec thorns;             // 0x50
    f32 wait;                             // 0x78
    bool field_0x7c;
    bool field_0x7d;
    u8 pad_0x7e[2];
    s32 kind;  // 0x80: 0 nailong, 1 nailugger, 2 neither
    u8 pad_0x84[0xc];
    bool field_0x90;
    u8 pad_0x91[3];
    f32 direction;  // 0x94

    // Draws a new wait from the range.
    void DrawWait(f32 max, f32 min) {
        const f64 r = (rand() & 0x7fff) * (1.0 / 32767.0);
        wait = min + (max - min) * static_cast<f32>(r);
    }
};

struct UnkNailongAI_l620064 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x146e8 - 0x38];
    UnkNailongAttack_l620064 attack;  // 0x146e8
    u8 pad_0x14848[0x14848 - 0x146e8 - sizeof(UnkNailongAttack_l620064)];
    UnkNailongState_l620064 state;  // 0x14848
};
static_assert(__builtin_offsetof(UnkNailongAI_l620064, attack.model) == 0x147e0, "layout");
static_assert(__builtin_offsetof(UnkNailongAI_l620064, state) == 0x14848, "layout");
static_assert(__builtin_offsetof(UnkNailongAI_l620064, state.field_0x90) == 0x148d8, "layout");

static inline bool IsNamed(UnkNailongSkeleton_l620064* skeleton, const char* text) {
    CRntString name(text);
    return skeleton->Name().key == name.key;
}

// Sets a colour of the mesh.
static inline void SetColour(UnkNailongMesh_l620064* mesh, u32 slot, const UnkVector4D& colour) {
    fn_71001436f4(reinterpret_cast<UnkStruct_71001436f4*>(mesh), slot, &colour, 1);
}


void fn_7100620064(UnkNailongAI_l620064* self) {
    UnkNailongState_l620064* state = &self->state;
    fn_7100369650(reinterpret_cast<char*>(self));
    UnkNailongSkeleton_l620064** skeleton = self->attack.model->skeleton;
    self->state.kind = 0x7fffffff;
    self->state.field_0x90 = false;
    if (*skeleton) {
        if (IsNamed(*skeleton, "NailongBones"))
            state->kind = 0;
        else
            state->kind = IsNamed(*skeleton, "NailuggerBones") ? 1 : 2;
        for (CStrId *id = (*skeleton)->bones, *end = id + (*skeleton)->bone_count; id != end; ++id)
            state->bones.PushBack(*id);
    }
    Append(state->thorns, CStrId("nailongthorn_01", true));

    UnkNailongAttack_l620064* attack = &self->attack;
    attack->field_0x150 = 0;
    if (void* animation = self->owner->field_0x220) {
        void* pose = fn_7101176d34(static_cast<UnkStruct_7101176ea8*>(animation),
                                   reinterpret_cast<void*>(0xe0917ab859ec05b5));
        if (pose) {
            for (CStrId *id = state->bones.data, *end = id + state->bones.count; id != end; ++id) {
                UnkMtx44_b46a2 mtx = Identity();
                fn_7101179878(reinterpret_cast<UnkAnimActionSetsOwner*>(animation), pose, 0, id->data->string.key, 0.0f,
                              &mtx, 2);
                CVector3D translation = Translation(mtx);
                CVector3D axis = AxisX(mtx);
                CVector2D position;
                fn_710007b430(&position, &translation);
                CVector2D direction;
                fn_710007b430(&direction, &axis);
                CStrId name = *id;
                UnkThornBone_l620064 bone(position, direction);
                bone.id = name;
                Append(state->thorn_bones, static_cast<UnkThornBone_l620064&&>(bone));
            }
        }
        UnkSendAction(animation, 0xe2ea001660c8ac66, 0xa8067db9aac6a143, 2,
                      base::global::timeline::AllLayers().bits);
    }
    state->field_0x7c = false;
    fn_7100620ba0(reinterpret_cast<UnkNailongAI_A3_b75*>(self));

    if (attack->side == 1) {
        state->direction = 1.0f;
        UnkSendAction(self->owner->field_0x220, 0x8cb3854fff886ed4, 0xf4061ff25a2163d6, 2,
                      base::global::timeline::AllLayers().bits);
    } else if (attack->side == 0) {
        state->direction = -1.0f;
        UnkSendAction(self->owner->field_0x220, 0x89dd56ad066a4a93, 0xf4061ff25a2163d6, 2,
                      base::global::timeline::AllLayers().bits);
    } else {
        state->direction = 1.0f;
        UnkSendAction(self->owner->field_0x220, 0xe2ea001660c8ac66, 0xf4061ff25a2163d6, 2,
                      base::global::timeline::AllLayers().bits);
    }

    switch (state->kind) {
    case 0:
    case 2:
        state->DrawWait(attack->nailong->max_wait, attack->nailong->min_wait);
        break;
    default:
        state->DrawWait(attack->nailugger->max_wait, attack->nailugger->min_wait);
        break;
    }
    attack->field_0x158 = 0;

    if (attack->link.Actor() && fn_7100382150(attack->link.Actor())) {
        auto* path = reinterpret_cast<UnkWeakTarget*>(fn_7100382150(attack->link.Actor()));
        AssignRef(&attack->wall_path, GetWeakHandle(path));
    }

    state->field_0x7d = false;
    if (state->kind == 2) {
        UnkVector4D colour(1.0f, 1.0f, 1.0f, 1.0f);
        fn_71001c287c(static_cast<UnkNailongRender_l620064*>(self->owner->field_0x228)->mesh->target, 0, 1, &colour, 1);
        colour.w = 0.0f;
        SetColour(static_cast<UnkNailongRender_l620064*>(self->owner->field_0x228)->mesh, 1, colour);
    } else {
        SetColour(static_cast<UnkNailongRender_l620064*>(self->owner->field_0x228)->mesh, 0,
                  UnkVector4D(0.0f, 0.0f, 0.0f, 1.0f));
    }
}
