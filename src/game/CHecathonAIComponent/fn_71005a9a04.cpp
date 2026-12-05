// CHecathonAIComponent's unit (unit 865): after the behaviour-tree base update the owner is added to the AI
// manager's set at +0x2b8, weak handles to what fn_7100382150 finds for the two links' actors are kept, then
// the state is reset from the tunable and the attack is reset. Names and layouts are placeholders.
#include "base/UnkRefHandle.h"
#include "game/CCharClassHecathonAIComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkManager_71726af468.h"
#include "game/behaviortree/CGoToWallFronPathAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkActor;
struct UnkNodeSet_b43a1;
void fn_71005ac8f4(UnkNodeSet_b43a1* self, u64 v);

struct UnkHecathonAI_b60;  // The same component, as CHecathonAIComponent_Timeline_b60.cpp lays it out.
void fn_71005a9eac(UnkHecathonAI_b60* self);

struct UnkHecathonTunable_l5a9a04 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    f32 field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    f32 field_0x54;
    f32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
    f32 field_0x64;
};

// A handle to an actor, resolved from its reflected source on first use.
struct UnkHecathonLink_l5a9a04 {
    u8 pad_0x0[0x8];
    u8 source[0x28];
    u32 state;
    u32 pad_0x34;
    base::UnkRefHandle handle;

    WeakHandle* Handle() {
        if (state == 1) {
            {
                UnkRefPtr fresh = fn_710023b580(source);
                fn_7100234f78(&handle, reinterpret_cast<const base::UnkRefHandle*>(&fresh));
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
static_assert(sizeof(UnkHecathonLink_l5a9a04) == 0x40, "layout");

struct UnkHecathonAI_l5a9a04 {
    u8 pad_0x0[0x30];
    u64 owner;  // 0x30
    u8 pad_0x38[0x146d8 - 0x38];
    UnkHecathonLink_l5a9a04 first_link;   // 0x146d8
    u8 pad_0x14718[0x8];
    UnkHecathonLink_l5a9a04 second_link;  // 0x14720
    u8 pad_0x14760[0x1477c - 0x14760];
    f32 field_0x1477c;
    f32 field_0x14780;
    f32 field_0x14784;
    u8 pad_0x14788[0x14794 - 0x14788];
    bool field_0x14794;
    u8 pad_0x14795[0x14798 - 0x14795];
    f32 field_0x14798;
    f32 field_0x1479c;
    f32 field_0x147a0;
    f32 field_0x147a4;
    f32 field_0x147a8;
    f32 field_0x147ac;
    f32 field_0x147b0;
    f32 field_0x147b4;
    f32 field_0x147b8;
    f32 field_0x147bc;
    f32 field_0x147c0;
    f32 field_0x147c4;
    bool field_0x147c8;
    bool field_0x147c9;
    bool field_0x147ca;
    bool field_0x147cb;
    bool field_0x147cc;
    bool field_0x147cd;
    bool field_0x147ce;
    bool field_0x147cf;
    bool field_0x147d0;
    bool field_0x147d1;
    bool field_0x147d2;
    bool field_0x147d3;
    u8 pad_0x147d4[0x4];
    WeakHandle* first;   // 0x147d8
    WeakHandle* second;  // 0x147e0
};
static_assert(__builtin_offsetof(UnkHecathonAI_l5a9a04, second_link) == 0x14720, "layout");
static_assert(__builtin_offsetof(UnkHecathonAI_l5a9a04, field_0x147c8) == 0x147c8, "layout");
static_assert(__builtin_offsetof(UnkHecathonAI_l5a9a04, second) == 0x147e0, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71005a9a04(UnkHecathonAI_l5a9a04* self) {
    fn_7100369650(reinterpret_cast<char*>(self));
    UnkManager_71726af468* m = g_unk_71726af468;
    if (!m) {
        m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    fn_71005ac8f4(reinterpret_cast<UnkNodeSet_b43a1*>(reinterpret_cast<char*>(m) + 0x2b8), self->owner);
    if (self->first_link.Actor() && fn_7100382150(self->first_link.Actor())) {
        auto* found = reinterpret_cast<UnkWeakTarget*>(fn_7100382150(self->first_link.Actor()));
        AssignRef(&self->first, GetWeakHandle(found));
    }
    if (self->second_link.Actor() && fn_7100382150(self->second_link.Actor())) {
        auto* found = reinterpret_cast<UnkWeakTarget*>(fn_7100382150(self->second_link.Actor()));
        AssignRef(&self->second, GetWeakHandle(found));
    }

    self->field_0x147c8 = true;
    self->field_0x147c9 = false;
    self->field_0x147ca = true;
    self->field_0x147cb = false;
    self->field_0x14794 = false;
    self->field_0x147cc = false;
    self->field_0x147d3 = false;
    self->field_0x147d1 = false;
    self->field_0x147d2 = true;
    self->field_0x147a4 = 0.0f;
    self->field_0x147a8 = 0.0f;
    self->field_0x147b0 = 0.0f;
    self->field_0x14784 = 0.0f;
    self->field_0x147c0 = 0.0f;
    self->field_0x147cd = false;
    self->field_0x147ce = false;
    self->field_0x147cf = false;
    self->field_0x147d0 = false;
    const auto* tunable = reinterpret_cast<const UnkHecathonTunable_l5a9a04*>(&g_unk_71726e8d00);
    self->field_0x1477c = tunable->field_0x44;
    self->field_0x14798 = tunable->field_0x48;
    self->field_0x1479c = tunable->field_0x4c;
    self->field_0x147ac = tunable->field_0x50;
    self->field_0x14780 = tunable->field_0x54;
    self->field_0x147a0 = tunable->field_0x58;
    self->field_0x147b4 = tunable->field_0x5c;
    self->field_0x147bc = tunable->field_0x60;
    self->field_0x147c4 = tunable->field_0x64;
    fn_71005a9eac(reinterpret_cast<UnkHecathonAI_b60*>(self));
    self->field_0x147b8 = self->field_0x147b4;
}
