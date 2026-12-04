// Unit 260: the main render pass of the owner at +0xf0's target. It draws the scene into the ring of bound targets,
// composes them and presents. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/tunable/CTunable.h"
#include "game/UnkBindList_b0237.h"
#include "game/UnkTU177.h"
#include "game/UnkTU179.h"
#include "game/UnkTU182.h"
#include "game/UnkTU259.h"
#include "game/UnkU64P_b0237.h"
#include "types.h"
#include "game/UnkTU151.h"

using base::global::CStrId;

struct UnkRenderTargetA1;
struct UnkBoundTarget;
struct UnkRenderOwner_b0237;
struct UnkRenderOwnerA1;
struct UnkGfxS_b0154;
struct UnkViewport_b0154s;
struct UnkGlobal_710b372a98;

extern CStrId g_unk_716e596078 __attribute__((visibility("hidden")));
extern CStrId g_unk_716e5960d0 __attribute__((visibility("hidden")));
extern CStrId g_unk_716e596190 __attribute__((visibility("hidden")));
extern CStrId g_unk_716e596198 __attribute__((visibility("hidden")));
extern CStrId g_unk_716e596210 __attribute__((visibility("hidden")));
extern void* g_unk_716e596000 __attribute__((visibility("hidden")));
extern void* g_unk_716e596018 __attribute__((visibility("hidden")));
extern u8 g_unk_716e596020 __attribute__((visibility("hidden")));
extern u8 g_unk_716e596024 __attribute__((visibility("hidden")));
extern u8 g_unk_716e596028 __attribute__((visibility("hidden")));
extern u8 g_unk_716e59602c __attribute__((visibility("hidden")));
extern f32 g_unk_716e596040 __attribute__((visibility("hidden")));
extern u32 g_unk_716e596540[6] __attribute__((visibility("hidden")));
extern u8 g_unk_7101a1e968 __attribute__((visibility("hidden")));
extern u8 g_unk_7101a1e96c __attribute__((visibility("hidden")));

void fn_71001d0c84(UnkRenderTargetA1* target, void* p, u32 n, s32 a, s32 b);
void fn_71001d1880(UnkRenderTargetA1* target, void* p, u32 n, u32 a);
void fn_71001d1c50(UnkRenderTargetA1* target, void* p, u32 n);
void fn_71001d44bc(UnkRenderTargetA1* target, void* a);
bool fn_71001d48cc(UnkRenderTargetA1* target, void* a, f32 b);
void fn_71001d4dbc(UnkRenderTargetA1* target, void* a, void* b);
void fn_71001d0ae4(UnkRenderTargetA1* target);
f32 fn_71001d0ac0(UnkRenderTargetA1* target);
f32 fn_71001d08f4(void* obj);
void fn_71001d0ad8(void* object, f32 value);
void fn_71001d0acc(void* object, f32 value);
void fn_71001d4be4(UnkGfxS_b0154* self, UnkViewport_b0154s* viewport, f32 r, f32 g, f32 b);
void fn_71001d69e4(UnkRenderTargetA1* target, u32 index, void* bound);
void fn_71001d69fc(UnkRenderTargetA1* target);
void fn_71001d72b4(void* a, f32 x, f32 y, void* b, bool flag);
void fn_71001cb588(UnkGlobal_710b372a98* self);
void fn_710015c3f0(UnkBoundTarget* target);
void fn_71001595d0();
bool fn_7100132a10();
void fn_7100160ef0(void* object, u32 a, u32 b, u64 c);
void fn_7100160cf0(u32 index, u32 value, u32 slot);

void fn_71001db968(UnkRenderOwnerA1* self);
void fn_71001dbfb0(UnkRenderOwnerA1* self);
void fn_71001da650(UnkRenderOwner_b0237* self, bool a, bool b, void* values);
void fn_71001da260(UnkRenderOwner_b0237* self);
void fn_71001da4e4(UnkRenderOwner_b0237* self);
void fn_71001db2b8(UnkRenderOwner_b0237* self);
void fn_71001db3b4(UnkRenderOwner_b0237* self, bool a, bool b);
void fn_71001dba58(UnkRenderOwner_b0237* self, void* id, void* p);
void fn_71001dbb74(UnkRenderOwner_b0237* self, u32 pass);
void fn_71001dbe3c(UnkRenderOwner_b0237* self, u64 id);
void* fn_71001dc0a0(UnkRenderOwner_b0237* self, void* bound, u32 a);
void* fn_71001dc3bc(UnkRenderOwner_b0237* self, void* a, u32 b);
void fn_71001dc608(UnkRenderOwner_b0237* self);
void fn_71001dd3a8(UnkRenderOwner_b0237* self);
void fn_71001ddc00(UnkRenderOwner_b0237* self);
void fn_71001de3a8(UnkRenderOwner_b0237* self);
void fn_71001da83c(UnkRenderOwner_b0237* self, bool a, bool b, u32* values, f32 scale);

struct __attribute__((packed)) UnkRect24_b0237 {
    u64 a, b, c;
};

struct UnkFlags_b0237 {
    u64 a, b, c;
    u16 flags;
    UnkFlags_b0237(u8 x, u8 y) {
        b = 0;
        c = 0;
        a = 0;
        flags = static_cast<u16>(x | (y << 8));
    }
};

struct UnkRenderOwner_b0237;

struct UnkOwnerVtable_l1da83c {
    void* slots[17];
    void (*vf_0x88)(UnkRenderOwner_b0237* self);
};

struct __attribute__((packed)) UnkRingState_l1da83c {
    u32 state;
    u64 a;
    u64 b;
};

struct UnkTargetData_l1da83c {
    u8 pad_0x0[0x3183618];
    u64 field_0x3183618;
    u32 field_0x3183620;
    u8 pad_0x3183624[0x3183660 - 0x3183624];
    u8 flag_0x3183660;
    u8 pad_0x3183661[0x318367b - 0x3183661];
    u8 flag_0x318367b;
};

struct UnkRenderOwner_b0237 {
    const UnkOwnerVtable_l1da83c* vtable;  // 0x0
    u8 block_0x8[0x28];  // 0x8
    void* field_0x30;  // 0x30
    u32 field_0x38;  // 0x38
    u8 pad_0x3c[0x6c];
    void* field_0xa8;  // 0xa8
    u32 field_0xb0;  // 0xb0
    u8 pad_0xb4[0x1c];
    void* field_0xd0;  // 0xd0
    u32 field_0xd8;  // 0xd8
    u8 pad_0xdc[0x4];
    void* field_0xe0;  // 0xe0
    u32 field_0xe8;  // 0xe8
    u8 pad_0xec[0x4];
    UnkRenderTargetA1* target;  // 0xf0
    void* field_0xf8;  // 0xf8
    UnkRect24_b0237 rect_0x100;  // 0x100
    u64 field_0x118;  // 0x118
    u32 field_0x120;  // 0x120
    u8 field_0x124[8];  // 0x124
    u32 field_0x12c;  // 0x12c
    f32 floats_0x130[3];  // 0x130
    u8 pad_0x13c[0x14];
    f32 field_0x150;  // 0x150
    f32 field_0x154;  // 0x154
    f32 field_0x158;  // 0x158
    u8 pad_0x15c[0x74];
    u8 block_0x1d0[8];  // 0x1d0
    u8 pad_0x1d8[0x88];
    UnkBoundTarget* slot_0x260;  // 0x260
    UnkBoundTarget* slot_0x268;  // 0x268
    UnkBoundTarget* slot_0x270;  // 0x270
    UnkBindList_b0237 list_0x278;  // 0x278
    u8 pad_0x308[0x110];
    void* field_0x418;  // 0x418
    u64 field_0x420;  // 0x420
    u32 field_0x428;  // 0x428
    u8 field_0x42c[8];  // 0x42c
    u32 field_0x434;  // 0x434
    f32 field_0x438;  // 0x438
    u8 field_0x43c;  // 0x43c
    u8 pad_0x43d[0x23];
    UnkBoundTarget* slot_0x460;  // 0x460
    UnkBoundTarget* slot_0x468;  // 0x468
    UnkBoundTarget* slots_0x470[3];  // 0x470
    u32 slot_index;  // 0x488
    u32 next_slot_index;  // 0x48c
    u8 pad_0x490[0x8];
    UnkBoundTarget* slot_0x498;  // 0x498
    u8 pad_0x4a0[0x2440];
    UnkSetupSub_b0237 sub_0x28e0;  // 0x28e0
    u8 pad_0x28e1[0x4d18 - 0x28e1];
    u32 field_0x4d18;  // 0x4d18
    u8 pad_0x4d1c[0x6548 - 0x4d1c];
    UnkSetupSub_b0237 sub_0x6548;  // 0x6548
    u8 pad_0x6549[0xadb8 - 0x6549];
    UnkRingState_l1da83c ring_0xadb8;  // 0xadb8
    u8 pad_0xadcc[0xae48 - 0xadcc];
    UnkBoundTarget* slot_0xae48;  // 0xae48
    u8 flag_0xae50;  // 0xae50

    // Takes the current ring slot, steps the index on and returns what the slot binds.
    void* NextBound() {
        UnkBoundTarget* cur = slots_0x470[slot_index];
        fn_710015c3f0(cur);
        u32 next = slot_index + 1;
        slot_index = next == 3 ? 0 : next;
        return fn_710015c450(cur);
    }

    // Binds the extra depth target as slot 9 with the fixed state of the composite passes.
    void BindDepthSlot(void* bound) {
        SetGraphicsSlotPointer(9, bound, 0);
        fn_71001606f0(9, bound != nullptr, 1);
        fn_7100160ab0(9, 1, 1);
        fn_7100160990(9, 1, 1);
        fn_7100160d50(9, 0, 1);
        fn_7100160cf0(9, 1, 1);
    }
};

struct UnkVec3u_l1da83c {
    u32 a, b, c;
};

void fn_71001da83c(UnkRenderOwner_b0237* self, bool a, bool b, u32* values, f32 scale) {
    if (!self->field_0xf8)
        return;
    UnkVec3u_l1da83c copy;
    copy.a = values[0];
    copy.b = values[1];
    copy.c = values[2];
    fn_71001da650(self, false, false, &copy);
    if (self->field_0x38 + self->field_0xd8 + self->field_0xe8 == 0)
        return;

    UnkRingState_l1da83c* ring = &self->ring_0xadb8;
    if (ring->state == 0)
        ring->state = 1;
    ring->a = 0;
    if (ring->state == 1) {
        ring->b = 0;
        ring->state = 2;
    }
    ring->b = 0;

    fn_71001d44bc(self->target, self->field_0xf8);
    fn_71001d0c84(self->target, self->field_0x30, self->field_0x38, -1, -1);
    fn_71001d1880(self->target, self->field_0xd0, self->field_0xd8, 1);
    fn_71001d1c50(self->target, self->field_0xe0, self->field_0xe8);
    UnkFlags_b0237 flags(0, 1);
    PushStencilStateAndApply(&flags);
    fn_71001cb604(self->target, 0, nullptr, nullptr, nullptr, nullptr);
    fn_71001cdd6c(self->target, g_unk_716e596078);
    fn_71001da260(self);
    fn_71001595d0();
    fn_71001da4e4(self);
    fn_71001595d0();
    if (self->field_0x43c)
        fn_71001db2b8(self);
    fn_71001db3b4(self, false, false);
    fn_71001cdd70(self->target);

    if (g_unk_716e596028 && fn_71001d48cc(self->target, nullptr, 1.0f)) {
        UnkBindList_b0237 list;
        list.items[0].v = reinterpret_cast<u64>(self->slots_0x470[self->slot_index]);
        list.count = 1;
        list.tail = fn_710015abd0();
        fn_71001cdba4(self->target, &list);
        fn_710015a860(0);
        fn_710015aa20(0);
        u32 rect[6];
        for (int i = 0; i < 6; i++)
            rect[i] = g_unk_716e596540[i];
        f32 scale = reinterpret_cast<UnkTargetData_l1da83c*>(self->target)->flag_0x318367b ? fn_71001d08f4(self->target)
                                                                                           : fn_71001d0ac0(self->target);
        rect[0] = static_cast<u32>(scale * static_cast<f32>(rect[0]));
        rect[1] = static_cast<u32>(scale * static_cast<f32>(rect[1]));
        rect[2] = static_cast<u32>(scale * static_cast<f32>(rect[2]));
        rect[3] = static_cast<u32>(scale * static_cast<f32>(rect[3]));
        fn_71001d4be4(reinterpret_cast<UnkGfxS_b0154*>(self->target), reinterpret_cast<UnkViewport_b0154s*>(rect), 0.0f,
                      0.0f, 0.0f);
        fn_71001cdd18(self->target);
    }

    f32 one = 1.0f;
    fn_71001db968(reinterpret_cast<UnkRenderOwnerA1*>(self));
    void* first = self->NextBound();
    fn_71001d69e4(self->target, 0, first);
    fn_71001dba58(self, first, self->slots_0x470[self->slot_index]);

    UnkTargetData_l1da83c* data = reinterpret_cast<UnkTargetData_l1da83c*>(self->target);
    u64 depthA = data->field_0x3183618;
    u32 depthB = data->field_0x3183620;
    void* depth = fn_710015c450(self->slot_0xae48);
    fn_7100160ef0(depth, depthB, 1, depthA);
    self->BindDepthSlot(depth);
    fn_71001dbb74(self, 1);

    void* second = self->NextBound();
    fn_71001d69e4(self->target, 1, second);
    fn_71001dba58(self, second, self->slots_0x470[self->slot_index]);

    bool docked = fn_7100132a10() & 1;
    if (g_unk_716e596020 != docked) {
        g_unk_716e596024 = docked;
        g_unk_716e596020 = docked;
        fn_71001d0ad8(self->target, docked ? one : 0.8f);
        fn_71001d0acc(self->target, g_unk_716e596020 ? one : 0.8f);
    }
    if (g_unk_716e596024)
        fn_71001dbe3c(self, reinterpret_cast<u64>(second));
    self->BindDepthSlot(depth);
    fn_71001dbb74(self, 2);
    fn_71001dbfb0(reinterpret_cast<UnkRenderOwnerA1*>(self));

    fn_71001cdd6c(self->target, g_unk_716e5960d0);
    fn_71001d69fc(self->target);
    g_unk_716e596018 = nullptr;
    fn_71001cdd6c(self->target, g_unk_716e596190);
    g_unk_716e596000 = fn_71001dc0a0(self, fn_710015c450(self->slots_0x470[self->slot_index]), 0);
    fn_71001cdd70(self->target);
    fn_71001cdd6c(self->target, g_unk_716e596198);
    g_unk_716e596018 = fn_71001dc3bc(self, g_unk_716e596000, 0);
    fn_71001cdd70(self->target);

    if (g_unk_7101a1e968) {
        bool lit = g_unk_7101a1e96c && g_unk_716e596040 * 0.172f != 0;
        bool force = reinterpret_cast<UnkTargetData_l1da83c*>(self->target)->flag_0x3183660 | g_unk_716e59602c;
        self->field_0x4d18 = force | lit;
        fn_71001dc608(self);
    } else {
        fn_71001cdd6c(self->target, g_unk_716e596210);
        void* bound = self->NextBound();
        fn_710015a3e0(false);
        if (fn_71001d48cc(self->target, nullptr, 1.0f)) {
            fn_7100160ab0(0, 0, 1);
            fn_7100160990(0, 0, 1);
            fn_71001d4dbc(self->target, bound, &self->rect_0x100);
        }
        fn_71001cdd70(self->target);
    }
    fn_71001cdd70(self->target);
    fn_71001dd3a8(self);
    fn_71001ddc00(self);
    if (self->field_0x438 < 1.0f) {
        fn_71001de3a8(self);
        self->field_0x43c = 0;
    }

    if (g_unk_716e596028 && fn_71001d48cc(self->target, nullptr, 1.0f)) {
        UnkBindList_b0237 list;
        list.items[0].v = reinterpret_cast<u64>(self->slots_0x470[self->slot_index]);
        list.count = 1;
        list.tail = fn_710015abd0();
        fn_71001cdba4(self->target, &list);
        fn_710015a860(0);
        fn_710015aa20(0);
        u32 rect[6];
        for (int i = 0; i < 6; i++)
            rect[i] = g_unk_716e596540[i];
        f32 scale = reinterpret_cast<UnkTargetData_l1da83c*>(self->target)->flag_0x318367b ? fn_71001d08f4(self->target)
                                                                                           : fn_71001d0ac0(self->target);
        rect[0] = static_cast<u32>(scale * static_cast<f32>(rect[0]));
        rect[1] = static_cast<u32>(scale * static_cast<f32>(rect[1]));
        rect[2] = static_cast<u32>(scale * static_cast<f32>(rect[2]));
        rect[3] = static_cast<u32>(scale * static_cast<f32>(rect[3]));
        fn_71001d4be4(reinterpret_cast<UnkGfxS_b0154*>(self->target), reinterpret_cast<UnkViewport_b0154s*>(rect), 0.0f,
                      0.0f, 0.0f);
        fn_71001cdd18(self->target);
    }

    self->next_slot_index = self->slot_index;
    fn_71001ced08(self->target, 0);
    fn_71001cb588(reinterpret_cast<UnkGlobal_710b372a98*>(self->target));
    fn_71001d0ae4(self->target);
    f32 viewScale = fn_71001d0ac0(self->target);
    f32 viewScale2 = fn_71001d08f4(self->target);
    void* bound = self->NextBound();
    fn_71001d72b4(self->target, viewScale, viewScale2, &bound, false);
    self->vtable->vf_0x88(self);
    self->field_0xf8 = nullptr;
    PopStateStackAndApplyNewTop(true);
    fn_71001cb604(self->target, 0, nullptr, nullptr, nullptr, nullptr);
}
