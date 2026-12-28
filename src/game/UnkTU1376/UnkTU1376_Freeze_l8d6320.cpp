// UnkTU1376 (CDoorLifeComponent's unit): switches the door's frozen state. Freezing plays the shield track and
// marks the door frozen; thawing opens the door if the scenario's blackboard says it was opened, undoes the
// fade, lets the light know and releases the door's two linked objects.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CCharClassLightingComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU341.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;

struct UnkLightingComponent2_8e7d20;
extern const u64 g_unk_710164b090;
extern const u64 g_unk_710164b0a0;
extern const u64 g_unk_710164b0a8;

struct UnkDoorDef_l8d6320 {
    u8 pad_0x0[0x128];
    bool field_0x128;
    u8 pad_0x129[0x12d - 0x129];
    bool field_0x12d;
};

struct UnkDoorLinked_l8d6320 {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

struct UnkDoorName_l8d6320 {
    CStrId name;
    u64 pad_0x8;
};

static const u32 kShieldFlags = 0x08000400;

struct UnkDoorFreeze_l8d6320 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x41b - 0x38];
    bool field_0x41b;
    bool field_0x41c;
    bool field_0x41d;
    u8 pad_0x41e;
    bool field_0x41f;
    u8 pad_0x420[0x644 - 0x420];
    u32 flags_a;  // 0x644
    u32 flags_b;  // 0x648
    u8 pad_0x64c[0x670 - 0x64c];
    UnkDoorName_l8d6320* values;  // 0x670
    u64* keys;                    // 0x678
    u32 count;                    // 0x680
    u8 pad_0x684[0x9f8 - 0x684];
    UnkDoorDef_l8d6320* def;  // 0x9f8
    UnkDoorLinked_l8d6320* links[2];  // 0xa00

    bool Shielded() const { return (flags_a & kShieldFlags) || (flags_b & kShieldFlags); }
};
static_assert(__builtin_offsetof(UnkDoorFreeze_l8d6320, flags_a) == 0x644, "layout");
static_assert(__builtin_offsetof(UnkDoorFreeze_l8d6320, values) == 0x670, "layout");
static_assert(__builtin_offsetof(UnkDoorFreeze_l8d6320, def) == 0x9f8, "layout");
static_assert(__builtin_offsetof(UnkDoorFreeze_l8d6320, links) == 0xa00, "layout");

static inline void PlayShield(UnkDoorFreeze_l8d6320* self, bool reverse) {
    fn_71008d0a08(reinterpret_cast<UnkDoorShieldLife6_ovb0001*>(self), &g_unk_7172731788, reverse, false);
}

void fn_71008d6320(UnkDoorLock* door, bool frozen) {
    UnkDoorFreeze_l8d6320* self = reinterpret_cast<UnkDoorFreeze_l8d6320*>(door);
    self->field_0x41f = false;
    UnkTimelineUserA5_b61* user = reinterpret_cast<UnkTimelineUserA5_b61*>(self);
    if (frozen) {
        if (self->field_0x41d) {
            self->field_0x41f = fn_71008d0a08(reinterpret_cast<UnkDoorShieldLife6_ovb0001*>(self), &g_unk_7172731788, true, false);
            if (self->field_0x41f)
                fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), 0.0f, 0.0f);
            fn_71008d2c28(user, &g_unk_710164b0a0);
        }
        if (self->def->field_0x128) {
            self->field_0x41f = true;
            fn_71008d2c28(user, &g_unk_710164b0a8);
        }
        return;
    }
    if (self->def->field_0x12d) {
        UnkGameManager* manager = g_unk_7101d47310;
        bool opened = false;
        CBlackboard* blackboard = &manager->field_0x968;
        CBlackboard::CSection* section;
        {
            CStrId section_id = fn_71011a2fbc(manager->field_0x608);
            section = fn_71010472e0(blackboard, section_id);
        }
        if (section) {
            u64 index = 0;
            u32 count = self->count;
            if (count) {
                u64* keys = self->keys;
                u64 key = (u64)g_unk_71727310c0.name.data;
                for (; index != count; ++index) {
                    if (keys[index] == key)
                        break;
                }
            }
            bool found = fn_710006d11c(section, &self->values[index].name, &opened);
            if (opened && found)
                OpenDoorUnlessOpen(self);
        }
    }
    if (self->field_0x41c) {
        if (self->Shielded() || (self->flags_a & 1) || (self->flags_b & 1) || fn_71008d89b0(self->owner)) {
            f32 target;
            if (self->Shielded())
                target = 0.0f;
            else
                target = 0.3f;
            fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), target, 0.0f);
            if (self->field_0x41f) {
                if (UnkUnit2186Object* light = fn_71008d5d2c(self->owner))
                    fn_71008e7d20(reinterpret_cast<UnkLightingComponent2_8e7d20*>(light), &g_unk_710164b098, false);
            }
        }
    }
    PlayShield(self, false);
    for (UnkDoorLinked_l8d6320* link : self->links) {
        if (link) {
            if (void* object = link->object)
                fn_7100232c68(object);
        }
    }
    if (self->def->field_0x128 && self->field_0x41b)
        fn_71008d2c28(user, &g_unk_710164b090);
}
