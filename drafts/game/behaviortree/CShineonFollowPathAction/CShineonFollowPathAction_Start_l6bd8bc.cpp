// behaviortree::CShineonFollowPathAction (unit 1056), the start: after the base start, hands the actor's
// navigation a kind-4 follow-path block built from the Shineon AI's path actor and its char class.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkTU365.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CFlyingFollowPathAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::reflection::ReflectedObject;

extern char g_unk_7101a264a8[];

struct UnkBreakableTarget {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

// As src/game/CMagnetMovablePlatformComponent/CMagnetMovablePlatformComponent_Point_b52.cpp declares it.
struct UnkDashPath;
struct UnkMagnetPathHolder_b52 {
    u8 unk_0x0[0x40];
    UnkDashPath* path;
};
UnkMagnetPathHolder_b52* fn_7100382150(UnkActor* actor);

// An optional parameter of a follow-path block: the value, then whether it was given.
template <typename T>
struct UnkPathValue_l6bd8bc {
    T value;
    bool set = false;

    void Set(T v) {
        value = v;
        set = true;
    }
};

struct UnkPathPoint_l6bd8bc {
    u32 x = 0;
    u32 y = 0;
    u32 z = 0;
    u8 set = 0;
};

struct UnkPathFlagged_l6bd8bc {
    u8 flag = 0;
    u64 field_0x8 = 0;
    u64 field_0x10 = 0;
};

// The block's byte list, freed with the block.
struct UnkPathList_l6bd8bc {
    base::global::CRntVector<u8> values{15};

    ~UnkPathList_l6bd8bc() {
        if (values.data) {
            values.count = 0;
            values.allocator->Free(values.data);
            values.capacity = 0;
        }
    }
};

// The follow-path block's base part (its vtable g_unk_7101a264d0).
struct UnkFollowPathParamsBase_l6bd8bc {
    void* vtable;                                  // 0x0
    UnkPathPoint_l6bd8bc field_0x8;                // 0x8
    UnkPathValue_l6bd8bc<u32> field_0x18;          // 0x18
    u64 field_0x20 = 0;                            // 0x20
    u64 field_0x28 = 0;                            // 0x28
    u8 field_0x30 = 0;                             // 0x30
    u32 kind = 0;                                  // 0x34
    void* path;                                    // 0x38
    bool has_path = false;                         // 0x40
    UnkPathValue_l6bd8bc<u32> field_0x44;          // 0x44
    UnkPathValue_l6bd8bc<u32> field_0x4c;          // 0x4c
    UnkPathValue_l6bd8bc<u32> field_0x54;          // 0x54
    UnkPathValue_l6bd8bc<u32> field_0x5c;          // 0x5c
    UnkPathValue_l6bd8bc<u32> field_0x64;          // 0x64
    UnkPathValue_l6bd8bc<u32> field_0x6c;          // 0x6c
    UnkPathValue_l6bd8bc<u32> field_0x74;          // 0x74
    UnkPathPoint_l6bd8bc field_0x7c;               // 0x7c
    u8 pad_0x8c[3];
    UnkPathValue_l6bd8bc<bool> field_0x8f;         // 0x8f
    UnkPathValue_l6bd8bc<bool> field_0x91;         // 0x91
    UnkPathValue_l6bd8bc<bool> field_0x93;         // 0x93
    u8 pad_0x95[6];
    UnkPathValue_l6bd8bc<bool> field_0x9b;         // 0x9b
    UnkPathValue_l6bd8bc<bool> field_0x9d;         // 0x9d
    UnkPathFlagged_l6bd8bc field_0xa0;             // 0xa0
    UnkPathFlagged_l6bd8bc field_0xb8;             // 0xb8
    u8 field_0xd0 = 0;                             // 0xd0
    UnkPathList_l6bd8bc list;                              // 0xd8
    u8 field_0x100 = 0;
    u8 pad_0x101;
    u8 field_0x102 = 0;
    u8 pad_0x103;
    u8 field_0x104 = 0;
    u8 pad_0x105;
    u8 field_0x106 = 0;
    u8 pad_0x107;

    UnkFollowPathParamsBase_l6bd8bc() { vtable = g_unk_7101a264d0 + 0x10; }
    ~UnkFollowPathParamsBase_l6bd8bc() { vtable = g_unk_7101a264d0 + 0x10; }
};
static_assert(__builtin_offsetof(UnkFollowPathParamsBase_l6bd8bc, field_0x7c) == 0x7c, "layout");
static_assert(__builtin_offsetof(UnkFollowPathParamsBase_l6bd8bc, field_0x91) == 0x91, "layout");
static_assert(__builtin_offsetof(UnkFollowPathParamsBase_l6bd8bc, list) == 0xd8, "layout");
static_assert(sizeof(UnkFollowPathParamsBase_l6bd8bc) == 0x108, "layout");

// The kind-4 follow-path block (vtable g_unk_7101a264a8): each value with its "set" flag after it.
struct UnkFollowPathParams_l6bd8bc : UnkFollowPathParamsBase_l6bd8bc {
    u32 field_0x108;
    bool has_0x108 = false;
    u8 pad_0x10d[3];
    u32 field_0x110;
    bool has_0x110 = false;
    bool field_0x115;
    bool has_0x115 = false;
    bool field_0x117;
    bool has_0x117 = false;
    bool field_0x119;
    bool has_0x119 = false;
    u8 pad_0x11b[1];
    u32 field_0x11c;
    bool has_0x11c = false;
    u8 pad_0x121[3];
    u32 field_0x124;
    bool has_0x124 = false;
    bool field_0x129;
    bool has_0x129 = false;
    u8 pad_0x12b[1];
    u32 field_0x12c;
    bool has_0x12c = false;
    u8 pad_0x131[3];
    u32 field_0x134;
    bool has_0x134 = false;
    bool field_0x139;
    bool has_0x139 = false;
    bool field_0x13b;
    bool has_0x13b = false;
    u8 pad_0x13d[3];
    u32 field_0x140;
    bool has_0x140 = false;
    u8 pad_0x145[3];
    u32 field_0x148;
    bool has_0x148 = false;
    bool field_0x14d;
    bool has_0x14d = false;
    bool field_0x14f;
    bool has_0x14f = false;
    u8 pad_0x151[3];
    u32 field_0x154;
    bool has_0x154 = false;
    u8 pad_0x159[3];
    u32 field_0x15c;
    bool has_0x15c = false;
    u8 pad_0x161[3];
    u32 field_0x164;
    bool has_0x164 = false;
    u8 pad_0x169[3];
    u32 field_0x16c;
    bool has_0x16c = false;
    u8 pad_0x171[7];

    UnkFollowPathParams_l6bd8bc() {
        vtable = g_unk_7101a264a8 + 0x10;
        kind = 4;
    }
};
static_assert(__builtin_offsetof(UnkFollowPathParams_l6bd8bc, field_0x139) == 0x139, "layout");
static_assert(__builtin_offsetof(UnkFollowPathParams_l6bd8bc, field_0x164) == 0x164, "layout");
static_assert(sizeof(UnkFollowPathParams_l6bd8bc) == 0x178, "layout");

struct UnkShineonCharClass_l6bd8bc : ReflectedObject {
    u8 pad_0x8[0x504];
    u32 field_0x50c;
    u32 field_0x510;
    u32 field_0x514;
    u32 field_0x518;
    u32 field_0x51c;
};
static_assert(__builtin_offsetof(UnkShineonCharClass_l6bd8bc, field_0x50c) == 0x50c, "layout");

struct UnkShineonAI_l6bd8bc : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* charclass;  // 0x10
    u8 pad_0x18[0x1338];
    u8 part[0x68];  // 0x1350
    u32 field_0x13b8;
};
static_assert(__builtin_offsetof(UnkShineonAI_l6bd8bc, part) == 0x1350, "layout");
static_assert(__builtin_offsetof(UnkShineonAI_l6bd8bc, field_0x13b8) == 0x13b8, "layout");

struct UnkShineonFollowPathAction_l6bd8bc {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
};

void fn_71006bd8bc(UnkShineonFollowPathAction_l6bd8bc* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    ReflectedObject* object = static_cast<ReflectedObject*>(self->actor->field_0x240);
    if (!object)
        return;
    bool is_ai = fn_710009d50c(object->refl_GetDynamicClass(), fn_71006bec7c());
    UnkShineonAI_l6bd8bc* ai = is_ai ? static_cast<UnkShineonAI_l6bd8bc*>(object) : nullptr;
    if (!is_ai)
        return;
    void* navigation = self->actor->field_0x298;
    if (!navigation)
        return;
    UnkFollowPathParams_l6bd8bc params;
    UnkBreakableTarget* target = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(ai->part));
    if (!target || !target->field_0x10)
        return;
    UnkMagnetPathHolder_b52* holder = fn_7100382150(static_cast<UnkActor*>(target->field_0x10));
    ReflectedObject* cc = ai->charclass;
    if (!cc || !fn_710009d50c(cc->refl_GetDynamicClass(), fn_71006bddd4()))
        return;
    UnkShineonCharClass_l6bd8bc* charclass = static_cast<UnkShineonCharClass_l6bd8bc*>(cc);
    params.path = &holder->unk_0x0[0x30];
    params.has_path = true;
    params.field_0x44.Set(static_cast<UnkShineonAI_l6bd8bc*>(self->actor->field_0x240)->field_0x13b8);
    params.field_0x18.Set(charclass->field_0x510);
    params.field_0x91.Set(false);
    params.field_0x93.Set(false);
    params.field_0x5c.Set(charclass->field_0x50c);
    params.field_0x139 = true;
    params.has_0x139 = true;
    params.field_0x13b = true;
    params.has_0x13b = true;
    params.field_0x148 = charclass->field_0x514;
    params.has_0x148 = true;
    params.field_0x140 = charclass->field_0x518;
    params.has_0x140 = true;
    params.field_0x164 = charclass->field_0x51c;
    params.has_0x164 = true;
    fn_71006f4b0c(navigation, &params, 1);
}
