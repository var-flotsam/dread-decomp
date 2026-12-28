// CSamusMagnetGloveMovementState::CParams unit: builds the action request of the current surface kind (+0x1c0),
// turning the mover's facing on the way, and sends it to the owner's animation component (+0x220).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/CVectorOps.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "types.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::operator-;
using base::math::operator*;

struct UnkMagnetTrackState_ovb0082;
struct UnkSegment2D;
struct UnkStruct_7101176ea8;
struct UnkRequest_7101176ea8;

ActionInsertRequest fn_71009ac5f8(UnkMagnetTrackState_ovb0082* self);

struct UnkMagnetMover_l9aca44 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual void vf_0x1b8();
    virtual void vf_0x1c0();
    virtual void vf_0x1c8();
    virtual void vf_0x1d0();
    virtual void vf_0x1d8();
    virtual void vf_0x1e0();
    virtual void vf_0x1e8();
    virtual void vf_0x1f0();
    virtual void vf_0x1f8();
    virtual void vf_0x200();
    virtual void vf_0x208(const CVector3D& dir);
    u8 pad_0x8[0x50];
    CVector3D facing;  // 0x58
    u8 pad_0x64[0x280 - 0x64];
    u8 frame[0x10];  // 0x280

};

struct UnkMagnetOwner_l9aca44 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;  // 0x220
};

struct UnkMagnetState_l9aca44 {
    u8 pad_0x0[0x30];
    UnkMagnetOwner_l9aca44* owner;  // 0x30
    UnkMagnetMover_l9aca44* mover;  // 0x38
    u8 pad_0x40[0x180];
    s32 surface;     // 0x1c0
    CVector3D back;  // 0x1c4
    u8 segment[0x260 - 0x1d0];  // 0x1d0
    CVector2D dir;              // 0x260
};

struct UnkMagnetState_l9ad000;
struct UnkMagnetUpdate_l9ad000;
bool fn_71009ad000(UnkMagnetState_l9ad000* self, const CVector2D* dir, const UnkSegment2D* seg, const CVector2D* push,
                   bool allowBack, bool allowForward, const UnkMagnetUpdate_l9ad000* frame,
                   ActionInsertRequest* request, bool* fell, bool* turned);
void fn_71009acd24(UnkMagnetState_l9aca44* self, f32 angle, const UnkSegment2D* seg, const CVector2D* push,
                   bool allowBack, bool allowForward, const void* frame, ActionInsertRequest* request, bool* fell,
                   bool* turned);

// TActionInsertFlagset with an assignment of its own, so that a request's assignment copies its two flag
// sets one by one after the block of plain members.
struct UnkInsertFlags_l9aca44 {
    u32 bits;

    explicit UnkInsertFlags_l9aca44(u32 bits_) : bits(bits_) {}
    UnkInsertFlags_l9aca44(const UnkInsertFlags_l9aca44& other) = default;
    UnkInsertFlags_l9aca44& operator=(const UnkInsertFlags_l9aca44& other) {
        bits = other.bits;
        return *this;
    }
};

// ActionInsertRequest with those flag sets.
struct UnkInsertRequest_l9aca44 {
    s64 action;                          // 0x0
    ActionBlendTime time;                // 0x8
    AnimTimeRef start;                   // 0x18
    UnkInsertFlags_l9aca44 insertFlags;  // 0x24
    UnkInsertFlags_l9aca44 layers;       // 0x28

    UnkInsertRequest_l9aca44(ActionBlendTime time_, AnimTimeRef start_, u32 layers_)
        : action(-1), time(time_), start(start_), insertFlags(0), layers(layers_) {}
};
static_assert(sizeof(UnkInsertRequest_l9aca44) == sizeof(ActionInsertRequest), "layout");

static inline const UnkInsertRequest_l9aca44& AsInsertRequest(const ActionInsertRequest& request) {
    return reinterpret_cast<const UnkInsertRequest_l9aca44&>(request);
}

bool fn_71009aca44(UnkMagnetState_l9aca44* self, bool turn) {
    UnkInsertRequest_l9aca44 request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                     base::global::timeline::AllLayers().bits);
    auto* track = reinterpret_cast<UnkMagnetTrackState_ovb0082*>(self);
    if (turn) {
        f32 angle = atan2f(self->dir.y, fabsf(self->dir.x));
        CVector2D push;
        {
            const CVector3D away = -self->mover->facing;
            fn_710007b430(&push, &away);
        }
        const UnkSegment2D* seg = reinterpret_cast<const UnkSegment2D*>(self->segment);
        bool unused;
        switch (self->surface) {
        case 1:
            fn_71009acd24(self, angle, seg, &push, false, false, self->mover->frame,
                          reinterpret_cast<ActionInsertRequest*>(&request), &unused, &unused);
            break;
        case 2: {
            const bool moved = fn_71009ad000(
                reinterpret_cast<UnkMagnetState_l9ad000*>(self), &self->dir, seg, &push, false, false,
                reinterpret_cast<const UnkMagnetUpdate_l9ad000*>(self->mover->frame),
                reinterpret_cast<ActionInsertRequest*>(&request), &unused, &unused);
            if (request.action == -1 && moved) {
                request = AsInsertRequest(fn_71009ac5f8(track));
                const CVector3D side = {-1.0f, 0.0f, 0.0f};
                self->mover->vf_0x208(side * self->mover->facing.x);
            }
            break;
        }
        case 0:
            self->mover->vf_0x208(-self->back);
            request = AsInsertRequest(fn_71009ac5f8(track));
            break;
        }
    } else {
        request = AsInsertRequest(fn_71009ac5f8(track));
    }
    return CAnimationComponent_SendActionRequestRecordToTrack(
        self->owner->animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
}
