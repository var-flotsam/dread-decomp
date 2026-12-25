// CDaivoSwarmControllerComponent's unit (tools/tu_map.py unit 768): lays the swarm's path out along the `side` and
// `forward` directions, stopping at the first leg that is blocked, and tries a straight way instead when the swarm
// stands between the path's end and the player.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "game/CRedenkiSwarmControllerComponent.h"
#include "game/SLogicPathNode.h"
#include "game/UnkGameManager.h"
#include "game/UnkPathPointVec.h"
#include "game/UnkTU2553.h"
#include "game/UnkVec3Result.h"
#include "game/UnkZeroVec_b0012.h"
#include "game_s2/UnkItem50.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector3D;

// A point of the path; its position comes from vf_0x18.
struct UnkPathNode_l4e092c {
    virtual void vf_0x0();
    virtual ~UnkPathNode_l4e092c();
    virtual const CVector3D& Position();
    CVector3D position;  // 0x8
    f32 radius;          // 0x14
    f32 field_0x18;
};
static_assert(sizeof(UnkPathNode_l4e092c) == 0x20, "UnkPathNode_l4e092c size");

// The path's points: how far each lies along the two directions, and the radius around it.
struct UnkPathLeg_l4e092c {
    f32 side;
    f32 forward;
    f32 field_0x8;
    f32 radius;  // 0xc
};
extern const UnkPathLeg_l4e092c g_unk_7101649bfc[6] __attribute__((visibility("hidden")));

// The first two of them, which the original folds into its code.
static const UnkPathLeg_l4e092c kFirstLegs_l4e092c[2] = {{-1000.0f, 0.0f, 0.0f, 100.0f}, {0.0f, 0.0f, 0.0f, 25.0f}};

// The path, as src/game/CFlockingSwarmControllerComponent/CFlockingSwarmControllerComponent_Ctor_ovb0063.cpp has it.
struct UnkSwarmPath_l4e092c {
    void** vtable;
    CRntVector<UnkPathNode_l4e092c> nodes;  // 0x8
    bool dirty;                             // 0x30
    f32 bounds[6];                          // 0x34

    UnkSwarmPath_l4e092c() : vtable(g_unk_7101cac938 + 2), nodes(0xf), dirty(true), bounds() {}
    ~UnkSwarmPath_l4e092c() {
        vtable = g_unk_7101cac938 + 2;
        nodes.Free();
    }
    UnkSwarmPath_l4e092c& operator=(UnkSwarmPath_l4e092c&& other) {
        nodes = static_cast<CRntVector<UnkPathNode_l4e092c>&&>(other.nodes);
        dirty = other.dirty;
        return *this;
    }

    void Add(const CVector3D& point) { fn_71010592b0(reinterpret_cast<UnkMinimapPath_CMinimapData*>(this), &point); }
};
static_assert(sizeof(UnkSwarmPath_l4e092c) == 0x50, "UnkSwarmPath_l4e092c size");

struct UnkDaivoEntity_l4e092c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64

    CVector3D Position() const { return CVector3D{x, y, z}; }
};

class UnkDaivoGroups_l4e092c {
public:
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 vf_0x28();
};

struct UnkDaivoSwarm_l4e092c {
    u8 pad_0x0[0x30];
    UnkDaivoEntity_l4e092c* owner;  // 0x30
    u8 pad_0x38[0x80 - 0x38];
    UnkDaivoGroups_l4e092c* field_0x80;
    u8 pad_0x88[0x1a4 - 0x88];
    f32 field_0x1a4;
    u8 pad_0x1a8[0x2bc - 0x1a8];
    f32 field_0x2bc;
    u8 pad_0x2c0[0x2c8 - 0x2c0];
    UnkSwarmPath_l4e092c path;  // 0x2c8
    u8 pad_0x318[0x395 - 0x318];
    bool moving;  // 0x395
    u8 pad_0x396[0x554 - 0x396];
    bool field_0x554;
    u8 pad_0x555[0x588 - 0x555];
    bool field_0x588;
    u8 pad_0x589[0x58c - 0x589];
    u32 field_0x58c;
};

struct UnkPathPoint_l4e1d14;
// As src/game/CDaivoSwarmControllerComponent/CDaivoSwarmControllerComponent_Advance_l4e1d14.cpp declares it.
// As src/game/SLogicPathNode/fn_7101059a58.cpp defines it.

// The dot product, its y term first.
static inline f32 DotYFirst_l4e092c(const CVector3D& a, const CVector3D& b) {
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

static inline void Send_l4e092c(UnkDaivoSwarm_l4e092c* self, UnkSwarmPath_l4e092c* path, const CVector3D& dir,
                                const f32& length, bool& blocked, const UnkZeroVec_b0012& offset, f32 radius) {
    fn_7100656f3c(reinterpret_cast<UnkDaivoSwarm_b0012*>(self), reinterpret_cast<UnkSwarmPath_b0012*>(path),
                  reinterpret_cast<const UnkVec3Result*>(&dir), &length, &blocked, &offset, radius, -1.0f);
}

void fn_71004e092c(UnkDaivoSwarm_l4e092c* self, const CVector3D* origin, const CVector3D* side,
                   const CVector3D* forward) {
    self->field_0x2bc = 1000.0f;
    self->field_0x1a4 = 1000.0f;
    self->field_0x588 = true;
    self->field_0x554 = false;
    self->path.nodes.Clear();
    self->moving = true;

    for (u32 i = 0; i < 2; ++i) {
        const UnkPathLeg_l4e092c& leg = kFirstLegs_l4e092c[i];
        self->path.Add(*side * leg.side + *origin + *forward * leg.forward);
        self->path.nodes.data[i].radius = leg.radius;
    }

    CVector3D across = *side;
    f32 y = 0.0f;
    f32 x = 0.0f;
    u32 last = 0;
    for (u32 i = 2; i < 6; ++i) {
        const UnkPathLeg_l4e092c& leg = g_unk_7101649bfc[i];
        bool blocked;  // unset in the original: fn_7100656f3c writes it
        UnkZeroVec_b0012 offset;
        const f32 dx = leg.side - x;
        const f32 dy = leg.forward - y;
        x = leg.side;
        y = leg.forward;
        const CVector3D dir = across * dx + *forward * dy;
        const f32 length = base::math::Length(dir);
        const f32 radius = leg.radius;
        Send_l4e092c(self, &self->path, dir, length, blocked, offset, radius);
        if (!blocked)
            continue;

        const u32 count = self->path.nodes.count;
        last = count - 1;
        if (i >= 4) {
            across.x = -across.x;
            if (count >= 2) {
                UnkPathNode_l4e092c& end = self->path.nodes.data[last];
                UnkPathNode_l4e092c& before = self->path.nodes.data[count - 2];
                const CVector3D along = base::math::Normalized(end.Position() - before.Position());
                const CVector3D stop = end.Position() - along * radius;
                if (DotYFirst_l4e092c(along, stop - before.Position()) >= 0.0f)
                    fn_71010590c0(reinterpret_cast<UnkPathPoint_l4e1d14*>(&end),
                                  reinterpret_cast<const UnkVec3Result*>(&stop));
                else if (count >= 4)
                    fn_7101059a58(reinterpret_cast<UnkPathPointVec*>(&self->path), last);
            }
        } else {
            self->field_0x554 = true;
        }
        break;
    }

    if (self->field_0x554) {
        const CVector3D end = self->path.nodes.data[last].Position();
        const CVector3D position = self->owner->Position();
        const CVector3D player = reinterpret_cast<UnkDaivoEntity_l4e092c*>(fn_7100dec788(g_unk_7101d47310))->Position();
        const CVector3D toPlayer = player - end;
        if (base::math::Dot(position - end, toPlayer) < 0.0f) {
            UnkSwarmPath_l4e092c path;
            for (u32 i = 0; i < 2; ++i) {
                const UnkPathLeg_l4e092c& leg = kFirstLegs_l4e092c[i];
                path.Add(*side * leg.side + *origin + *forward * leg.forward);
                path.nodes.data[i].radius = leg.radius;
            }

            UnkZeroVec_b0012 offset;
            bool blocked;  // unset in the original: fn_7100656f3c writes it
            const CVector3D dir = *side * 500.0f + *forward * 250.0f;
            const f32 length = base::math::Length(dir);
            Send_l4e092c(self, &path, dir, length, blocked, offset, 30.0f);
            if (!blocked) {
                self->field_0x554 = false;
                self->path = static_cast<UnkSwarmPath_l4e092c&&>(path);
            }
        }
    }
    self->field_0x58c = self->field_0x80->vf_0x28();
}
