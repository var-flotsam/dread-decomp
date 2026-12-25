// UnkTU811 (CEmmyAIComponent's unit): keeps track of where the player goes. While they stay in one place for long,
// the E.M.M.I. looks for a vantage point or starts discharging its level; once they are away from that point, or it
// loses them, the track starts over.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkEmmyAI_l544198;
struct UnkEmmyTracker_l543cd0;
struct UnkTunableManager_ldaaae0;
bool fn_7100544198(UnkEmmyAI_l544198* self);
void fn_7100543cd0(UnkEmmyTracker_l543cd0* self, const CVector2D* pos, f32 dt);
bool fn_7100daaae0(UnkTunableManager_ldaaae0* self, u32 key);
extern CStrId g_unk_71726e2000 __attribute__((visibility("hidden")));

struct UnkPointNode_l542988 {
    CVector2D point;
    UnkPointNode_l542988* next;  // 0x8
};

struct UnkValueNode_l542988 {
    f32 value;
    UnkValueNode_l542988* next;  // 0x8
};

// A bounded history: its capacity and the list of samples.
template <class Node>
struct UnkHistory_l542988 {
    u32 capacity;
    u8 pad_0x4[0xc];
    base::UnkLinkedList<Node> list;  // 0x10
    u8 pad_0x38[0x38];

    Node* At(u32 index) const {
        Node* node = list.head;
        for (u32 i = 0; i < index; ++i)
            node = node->next;
        return node;
    }
};

// Where the player was lately (fn_7100543cd0 samples it) and for how long they have stayed around there.
struct UnkTracker_l542988 {
    UnkHistory_l542988<UnkPointNode_l542988> positions;  // 0x0
    UnkHistory_l542988<UnkValueNode_l542988> spreads;    // 0x70
    UnkHistory_l542988<UnkPointNode_l542988> means;      // 0xe0
    u8 pad_0x150[0x8];
    f32 max_loose_time;  // 0x158
    f32 max_tight_time;  // 0x15c
    f32 tight_spread;    // 0x160
    f32 loose_spread;    // 0x164
    f32 interval;        // 0x168
    f32 timer;           // 0x16c
    f32 tight_time;      // 0x170
    f32 loose_time;      // 0x174

    void Reset() {
        positions.list.Clear();
        spreads.list.Clear();
        means.list.Clear();
        timer = 0.0f;
        tight_time = 0.0f;
        loose_time = 0.0f;
    }

    // The largest spread in the history.
    f32 MaxSpread() const {
        f32 max = 0.0f;
        for (u32 i = 0; i < spreads.list.count; ++i) {
            const f32 spread = spreads.At(i)->value;
            max = max > spread ? max : spread;
        }
        return max;
    }
};
static_assert(__builtin_offsetof(UnkTracker_l542988, tight_spread) == 0x160, "UnkTracker_l542988 layout");

struct UnkSettings_l542988 {
    u8 pad_0x0[0x1dd];
    bool uses_vantage;  // 0x1dd
    bool discharges;    // 0x1de
};

struct UnkSettingsSource_l542988 {
    void** vtable;

    UnkSettings_l542988* Get() {
        return reinterpret_cast<UnkSettings_l542988* (*)(UnkSettingsSource_l542988*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkEmmyAI_l542988 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x29ee0 - 0x38];
    UnkSettingsSource_l542988* settings;  // 0x29ee0
    u8 pad_0x29ee8[0x29f14 - 0x29ee8];
    bool discharging;  // 0x29f14
    u8 pad_0x29f15[0x29f1c - 0x29f15];
    f32 check_timer;     // 0x29f1c
    f32 check_interval;  // 0x29f20
    u8 pad_0x29f24[0x2a038 - 0x29f24];
    UnkTracker_l542988 tracker;  // 0x2a038
    u8 pad_0x2a1b0[0x2a1bc - 0x2a1b0];
    f32 cooldown;       // 0x2a1bc
    bool stays_put;     // 0x2a1c0
    CVector3D vantage;  // 0x2a1c4
};
static_assert(__builtin_offsetof(UnkEmmyAI_l542988, tracker) == 0x2a038, "UnkEmmyAI_l542988 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l542988, vantage) == 0x2a1c4, "UnkEmmyAI_l542988 layout");

static inline UnkManager_71726af468* AIManager_l542988() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

// Whether the AI manager holds a point of the vantage kind.
static inline bool HasVantage() {
    return fn_7100daaae0(reinterpret_cast<UnkTunableManager_ldaaae0*>(AIManager_l542988()), 0);
}

inline CVector3D Position_l542988(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

inline f32 DistanceSquared_l542988(const CVector3D& a, const CVector3D& b) {
    const f32 dx = a.x - b.x;
    const f32 dy = a.y - b.y;
    const f32 flat = dx * dx + dy * dy;
    const f32 dz = a.z - b.z;
    return flat + dz * dz;
}

void fn_7100542988(UnkEmmyAI_l542988* self, f32 dt) {
    auto* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (animation && fn_710117b348(animation, fn_7100c0f988())) {
        if (HasVantage()) {
            const CVector3D position = Position_l542988(fn_7100d7c990(self->owner));
            if (DistanceSquared_l542988(self->vantage, position) > self->tracker.tight_spread) {
                self->tracker.Reset();
                fn_7100daa92c(AIManager_l542988(), CStrId(g_unk_71726e2000), 0);
            }
        }
        return;
    }

    const f32 x = fn_7100d7c990(self->owner)->field_0x44;
    const f32 y = fn_7100d7c990(self->owner)->field_0x54;
    const CVector2D point = {x, y};
    self->check_timer -= dt;
    const bool has_vantage = HasVantage();
    const CVector3D position = Position_l542988(fn_7100d7c990(self->owner));
    const bool away = DistanceSquared_l542988(self->vantage, position) > self->tracker.tight_spread;
    self->cooldown -= dt;
    fn_7100543cd0(reinterpret_cast<UnkEmmyTracker_l543cd0*>(&self->tracker), &point, dt);
    if (!(self->check_timer < 0.0f))
        return;
    self->check_timer = self->check_interval;

    if (fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self))) {
        // Whether the player has stayed around the same place for long.
        const UnkTracker_l542988& tracker = self->tracker;
        const f32 spread = tracker.MaxSpread();
        bool stays_put;
        if ((spread < tracker.tight_spread && tracker.max_tight_time < tracker.tight_time) ||
            (spread < tracker.loose_spread && tracker.loose_time > tracker.max_loose_time)) {
            self->stays_put = stays_put = true;
            if (!has_vantage) {
                if (self->settings->Get()->uses_vantage && fn_7100544198(reinterpret_cast<UnkEmmyAI_l544198*>(self)))
                    return;
                if (self->settings->Get()->discharges)
                    self->discharging = true;
                return;
            }
        } else {
            self->stays_put = stays_put = false;
        }
        if (away && has_vantage) {
            self->tracker.Reset();
            fn_7100daa92c(AIManager_l542988(), CStrId(g_unk_71726e2000), 0);
        } else if (!stays_put && self->discharging) {
            self->tracker.Reset();
            self->discharging = false;
        }
    } else if (fn_7100543b30(reinterpret_cast<UnkEmmyAIView*>(self))) {
        self->tracker.Reset();
        self->discharging = false;
        if (HasVantage())
            fn_7100daa92c(AIManager_l542988(), CStrId(g_unk_71726e2000), 0);
    }
}
