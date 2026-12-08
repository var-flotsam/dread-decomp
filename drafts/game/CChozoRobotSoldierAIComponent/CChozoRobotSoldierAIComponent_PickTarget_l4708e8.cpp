// CChozoRobotSoldierAIComponent's unit (tools/tu_map.py unit 694): picks the actor the soldier paths to
// (+0x27760) from its three candidate pickers (+0x27628, +0x27690, +0x276f8), asking fn_710047494c for a
// path to each. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkUnit392Owner;
struct UnkTU392Ranker;
struct UnkUnit392Query_b69;
struct UnkUnit392Filter_b69;
struct UnkAIComponent_CAIComponent;

void fn_71002c57cc(UnkUnit392Owner* self);
void* fn_71002c5514(UnkTU392Ranker* self);
u64 fn_71002c58a4(char* p0);
UnkUnit392Filter_b69* fn_71002c5818(UnkUnit392Query_b69* self, void* arg);
bool fn_7101109e8c(UnkAIComponent_CAIComponent* self, UnkNavMeshHit* side);

struct UnkSoldierAI {
    u8 pad_0x0[0x30];
    UnkActor* owner;
};

struct UnkSoldierAIRef {
    UnkSoldierAI* ai;
};

bool fn_710047494c(UnkSoldierAIRef* self, UnkActor* from, const UnkNavMeshHit* goal, u32* found, void* path);

// The manager's focus actor at +0x2a0.
struct UnkManagerFocus_l4708e8 {
    u8 pad_0x0[0x2a0];
    UnkActor* focus;
};

// One candidate picker (0x68 bytes).
struct UnkSoldierPicker_l4708e8 {
    u8 pad_0x0[0x68];
};

// The path the soldier follows: done at +0x8.
struct UnkSoldierPath_l4708e8 {
    u8 pad_0x0[0x8];
    bool done;
};

struct UnkRobotSoldierAI_l4708e8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x121e - 0x38];
    bool field_0x121e;
    u8 pad_0x121f[0x19c0 - 0x121f];
    bool field_0x19c0;
    u8 pad_0x19c1[0x14b8c - 0x19c1];
    u32 found;  // 1 when a path was found, 2 once it is followed
    UnkSoldierPath_l4708e8 path;
    u8 pad_0x14b99[0x27628 - 0x14b99];
    UnkSoldierPicker_l4708e8 pickers[3];
    UnkActor* current;
};
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l4708e8, path) == 0x14b90, "layout");
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l4708e8, current) == 0x27760, "layout");

static inline UnkManager_71726af468* GetManager() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return g_unk_71726af468;
}

static inline bool IsFocus(UnkRobotSoldierAI_l4708e8* self) {
    UnkManagerFocus_l4708e8* manager = reinterpret_cast<UnkManagerFocus_l4708e8*>(GetManager());
    UnkActor* owner = self->owner;
    return manager->focus == owner;
}

static inline void Reset(UnkSoldierPicker_l4708e8* picker) {
    fn_71002c57cc(reinterpret_cast<UnkUnit392Owner*>(picker));
}

// Ranks the picker's candidates again and returns its best one.
static inline UnkActor* Next(UnkSoldierPicker_l4708e8* picker) {
    fn_71002c5514(reinterpret_cast<UnkTU392Ranker*>(picker));
    return reinterpret_cast<UnkActor*>(fn_71002c58a4(reinterpret_cast<char*>(picker)));
}

static inline void ResetAll(UnkRobotSoldierAI_l4708e8* self) {
    Reset(&self->pickers[0]);
    Reset(&self->pickers[1]);
    Reset(&self->pickers[2]);
    self->found = 0;
    self->current = nullptr;
}

static inline bool Settled(UnkRobotSoldierAI_l4708e8* self) {
    return self->found != 0 && self->path.done;
}

static inline bool PathTo(UnkSoldierAIRef* ref, UnkRobotSoldierAI_l4708e8* self, UnkActor* to,
                          const UnkNavMeshHit& goal) {
    return fn_710047494c(ref, to, &goal, &self->found, &self->path);
}

void fn_71004708e8(UnkRobotSoldierAI_l4708e8* self, bool reset) {
    if (reset)
        ResetAll(self);
    if (fn_71011057fc(reinterpret_cast<UnkRobotSoldierAI_A2_b69*>(self)) || !self->field_0x121e) {
        ResetAll(self);
        return;
    }
    UnkSoldierAIRef ref = {reinterpret_cast<UnkSoldierAI*>(self)};
    if (IsFocus(self) && self->field_0x19c0) {
        Reset(&self->pickers[0]);
        Reset(&self->pickers[1]);
        self->found = 0;
        self->current = nullptr;
        return;
    }

    UnkNavMeshHit goal;
    fn_7101109e8c(reinterpret_cast<UnkAIComponent_CAIComponent*>(self), &goal);
    if (self->found == 1)
        self->found = 2;

    if (IsFocus(self)) {
        if (self->current &&
            (fn_71002c5818(reinterpret_cast<UnkUnit392Query_b69*>(&self->pickers[2]), self->current) ||
             (!Settled(self) && !PathTo(&ref, self, self->current, goal))))
            self->current = nullptr;
        if (!self->current) {
            self->current = Next(&self->pickers[2]);
            if (self->current)
                PathTo(&ref, self, self->current, goal);
        }
    } else {
        UnkActor* next = nullptr;
        if (self->current && (Settled(self) || PathTo(&ref, self, self->current, goal)))
            next = Next(&self->pickers[1]);
        if (!next) {
            UnkActor* first = Next(&self->pickers[0]);
            if (first) {
                if (PathTo(&ref, self, first, goal)) {
                    self->current = first;
                    next = Next(&self->pickers[1]);
                }
                if (!next)
                    next = first;
            } else {
                self->found = 0;
                self->current = nullptr;
            }
        }
        if (next && (self->current != next || !Settled(self))) {
            self->current = next;
            PathTo(&ref, self, next, goal);
        }
    }

    UnkActor* current = self->current;
    if (current && self->found == 2 && !PathTo(&ref, self, current, goal))
        self->current = nullptr;
}
