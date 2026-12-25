// CYamplotXAIComponent's unit (tools/tu_map.py unit 1109): picks a jump animation. In a concat track the name's
// "_startcrouch" version is used when the actor's animations have it. A fall ("fall_...") that would land on the
// target's body next to a wall uses the "h0" version instead, and lands short of the place its number tells.
// Otherwise the base's choice (fn_710110fbc8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/UnkTU57.h"
#include "game/logic/collision/COBoxShape2D.h"
#include "reflected/CCharClassYamplotXConcatSLTrack.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkRobotSoldierAI_l4716e0;
struct UnkJumpInfo_l4716e0;
void fn_710110fbc8(UnkRobotSoldierAI_l4716e0* self, UnkJumpInfo_l4716e0* info, CStrId* anim);
bool CRntString_EqualsIgnoreCase(const CRntString* self, const char* str);

using UnkName_l6f123c = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

struct UnkNameById_l6f123c : UnkName_l6f123c {
    explicit UnkNameById_l6f123c(const CStrId* id) { CRntString_AssignStrId(Str(), id); }
};

// The first `length` characters of `text`.
struct UnkNameTail_l6f123c : UnkName_l6f123c {
    UnkNameTail_l6f123c(const char* text, u32 length) { CRntString_AssignPrefix(Str(), text, length); }
};
struct UnkNamePart_l6f123c : UnkBufferString<0x20, g_unk_7101a1b5a0> {
    explicit UnkNamePart_l6f123c(const char* text) : UnkBufferString(text) {}
    UnkNamePart_l6f123c(const char* text, u32 length) { CRntString_AssignPrefix(Str(), text, length); }
};

struct UnkYamplotOwner_l6f123c {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x220 - 0x78];
    void* animation;  // 0x220
    u8 pad_0x228[0x37c - 0x228];
    f32 radius;  // 0x37c
};
static_assert(__builtin_offsetof(UnkYamplotOwner_l6f123c, radius) == 0x37c, "layout");

struct UnkYamplotXAI_l6f123c {
    u8 pad_0x0[0x30];
    UnkYamplotOwner_l6f123c* owner;  // 0x30
};

// One end of a jump: the path node (-1 when there is none) and where it is.
struct UnkJumpEnd_l6f123c {
    s16 field_0x0;
    s16 node;  // 0x2
    f32 x;     // 0x4
    f32 y;     // 0x8
    u8 pad_0xc[0x10];
};
struct UnkJumpInfo_l6f123c {
    UnkJumpEnd_l6f123c from;  // 0x0
    UnkJumpEnd_l6f123c to;    // 0x1c
    CStrId anim;              // 0x38
};
static_assert(__builtin_offsetof(UnkJumpInfo_l6f123c, anim) == 0x38, "layout");

// Lowers `distance` by the length of the ground's sides from `place`, one way (0) or the other (1).
struct UnkYamplotXAI_l6f19fc;
bool fn_71006f19fc(UnkYamplotXAI_l6f19fc* self, u32 direction, UnkVec2Result place, f32* distance);

// A box shape on the stack.
struct UnkBoxShape_l6f123c {
    void** vtable;
    u8 body[0xd0];

    explicit UnkBoxShape_l6f123c(const UnkRotatedShapeDesc_a48fe0& desc) {
        fn_7100d68324(reinterpret_cast<UnkRotatedShape_a48fe0*>(this), &desc);
    }
    ~UnkBoxShape_l6f123c() { fn_7100d6845c(reinterpret_cast<UnkRotatedShape_a48fe0*>(this)); }
};

// A hit object, released through its vtable when its count drops to zero.
struct UnkHitRef_l6f123c {
    base::RefCounted* ptr;

    UnkHitRef_l6f123c() : ptr(nullptr) {}
    ~UnkHitRef_l6f123c() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

// A collision hit: the object hit and a second reference, an id, the point, two vectors and flags.
struct UnkHit_l6f123c {
    UnkHitRef_l6f123c object;
    UnkHitRef_l6f123c field_0x8;
    s32 id;
    CVector3D point;
    CVector3D field_0x20;
    CVector3D normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l6f123c()
        : id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f}, field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l6f123c) == 0x48, "UnkHit_l6f123c layout");

// The segment query's callback object: the closest hit so far and the query's origin.
struct UnkSegmentQuery_l6f123c {
    void** vtable;
    UnkHit_l6f123c hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l6f123c(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l6f123c() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l6f123c {
    UnkVec2Result start;
    UnkVec2Result end;
    UnkVec2Result delta;

    UnkSegment_l6f123c(const UnkVec2Result& s, const UnkVec2Result& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

inline UnkVec2Result Position_l6f123c(const UnkYamplotOwner_l6f123c* owner) {
    return UnkVec2Result(owner->transform.m[3], owner->transform.m[7]);
}

inline bool HasAnimation_l6f123c(const UnkYamplotXAI_l6f123c* self, const CStrId& id) {
    return fn_7101176e78(static_cast<UnkStruct_7101176ea8*>(self->owner->animation),
                         reinterpret_cast<void*>(id.data->Key()), nullptr);
}

void fn_71006f123c(UnkYamplotXAI_l6f123c* self, UnkJumpInfo_l6f123c* info, CStrId* anim) {
    f32 from_y = info->from.y;
    f32 to_y = info->to.y;
    bool replaced = false;
    auto* animation = static_cast<UnkAnimationComponent*>(self->owner->animation);
    if (animation && info->from.node != -1 && info->to.node != -1 &&
        fn_710117b348(animation, CCharClassYamplotXConcatSLTrack::refl_GetClass())) {
        UnkNameById_l6f123c name(anim);
        CRntString_AppendCString(name.Str(), "_startcrouch");
        CStrId id(*name.Str(), true);
        if (HasAnimation_l6f123c(self, id)) {
            *anim = id;
            replaced = true;
        }
    }
    if (from_y > to_y) {
        UnkNameById_l6f123c name(anim);
        if (CRntString_Contains(name.Str(), "fall_")) {
            f32 x = info->to.x;
            f32 y = info->to.y;
            f32 radius = self->owner->radius;
            UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
            if (void* body = fn_71010d7a6c(target->field_0x200)) {
                f32 center_y = y + radius;
                UnkRotatedShapeDesc_a48fe0 desc;
                desc.center = {x, center_y};
                desc.axis_x = {1.0f, 0.0f};
                desc.axis_y = {-0.0f, 1.0f};
                desc.size = {300.0f, 200.0f};
                desc.angle = 0.0f;
                desc.field_0x24 = 0;
                UnkBoxShape_l6f123c box(desc);
                Matrix44 identity;
                base::math::CopyMatrix(&identity, g_unk_7101a1a680);
                if (fn_7100d57ca0(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(&box), &identity, body, nullptr, 0)) {
                    UnkNamePart_l6f123c number(name.Str()->data + 6, 1);
                    const UnkVec2Result start =Position_l6f123c(self->owner);
                    const Matrix44& axes = fn_710002614c(&self->owner->transform);
                    const CVector2D up = {axes.m[1], axes.m[5]};
                    f32 length = self->owner->radius + 50.0f;
                    // The end is the way down alone, without the start added, as in the original.
                    UnkSegment_l6f123c down(start, UnkVec2Result(-(up.x * length), -(up.y * length)));
                    UnkSegmentQuery_l6f123c query(CVector3D{x, center_y, 0.0f});
                    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
                    if (fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&down), &query, 2)) {
                        bool by_wall;
                        {
                            f32 distance = 400.0f;
                            if (info->to.x > info->from.x)
                                fn_71006f19fc(reinterpret_cast<UnkYamplotXAI_l6f19fc*>(self), 0, UnkVec2Result(x, y),
                                              &distance);
                            else
                                fn_71006f19fc(reinterpret_cast<UnkYamplotXAI_l6f19fc*>(self), 1, UnkVec2Result(x, y),
                                              &distance);
                            by_wall = distance < 250.0f;
                        }
                        if (by_wall) {
                            UnkNamePart_l6f123c prefix(name.Str()->data, 5);
                            UnkNamePart_l6f123c height("h0");
                            u32 rest_length = name.Str()->length - 7;
                            UnkNameTail_l6f123c rest(name.Str()->data + 7, rest_length);
                            UnkName_l6f123c short_name;
                            CRntString_Assign(short_name.Str(), prefix.Str());
                            CRntString_Append(short_name.Str(), height.Str());
                            CRntString_Append(short_name.Str(), rest.Str());
                            CStrId id(*short_name.Str(), true);
                            if (HasAnimation_l6f123c(self, id)) {
                                *anim = id;
                                f32 land_x = info->to.x;
                                f32 land_y = info->to.y;
                                f32 back = CRntString_EqualsIgnoreCase(number.Str(), "1")
                                               ? 100.0f
                                               : CRntString_EqualsIgnoreCase(number.Str(), "2") ? 200.0f : 0.0f;
                                if (info->to.x > info->from.x)
                                    back = -back;
                                land_x += back;
                                info->anim = *anim;
                                info->to.x = land_x;
                                info->to.y = land_y;
                            }
                        }
                    }
                }
            }
        }
    }
    if (!replaced)
        fn_710110fbc8(reinterpret_cast<UnkRobotSoldierAI_l4716e0*>(self), reinterpret_cast<UnkJumpInfo_l4716e0*>(info),
                      anim);
}
