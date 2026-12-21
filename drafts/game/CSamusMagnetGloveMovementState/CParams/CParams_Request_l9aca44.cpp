// CSamusMagnetGloveMovementState::CParams unit: builds the action request of the current surface kind (+0x1c0),
// turning the mover's facing on the way, and sends it to the owner's animation component (+0x220).
// Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "types.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkMagnetTrackState_ovb0082;
struct UnkSegment2D;

ActionInsertRequest fn_71009ac5f8(UnkMagnetTrackState_ovb0082* self);

struct UnkMagnetMover_l9aca44 {
    void** vtable;
    u8 pad_0x8[0x50];
    CVector3D facing;  // 0x58
    u8 pad_0x64[0x280 - 0x64];
    u8 frame[0x10];  // 0x280

    void vf_0x208(const CVector3D* dir) {
        reinterpret_cast<void (*)(UnkMagnetMover_l9aca44*, const CVector3D*)>(vtable[0x208 / 8])(this, dir);
    }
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
    s32 surface;  // 0x1c0
    CVector3D back;  // 0x1c4
    u8 pad_0x1d0[0x260 - 0x1d0];
    CVector2D dir;  // 0x260
};

bool fn_71009ad000(UnkMagnetState_l9aca44* self, const CVector2D* dir, const UnkSegment2D* seg, const CVector2D* push,
                   bool allowBack, bool allowForward, const void* frame, ActionInsertRequest* request, bool* fell,
                   bool* turned);
void fn_71009acd24(UnkMagnetState_l9aca44* self, f32 angle, const UnkSegment2D* seg, const CVector2D* push,
                   bool allowBack, bool allowForward, const void* frame, ActionInsertRequest* request, bool* fell,
                   bool* turned);

static inline CVector3D Negated(const CVector3D& v) {
    return {-v.x, -v.y, -v.z};
}

bool fn_71009aca44(UnkMagnetState_l9aca44* self, bool turn) {
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    if (turn) {
        f32 angle = atan2f(self->dir.y, fabsf(self->dir.x));
        CVector2D push;
        {
            CVector3D away = Negated(self->mover->facing);
            fn_710007b430(&push, &away);
        }
        const UnkSegment2D* seg = reinterpret_cast<const UnkSegment2D*>(reinterpret_cast<u8*>(self) + 0x1d0);
        bool fell;
        bool refresh = false;
        switch (self->surface) {
        case 0: {
            CVector3D back = Negated(self->back);
            self->mover->vf_0x208(&back);
            refresh = true;
            break;
        }
        case 1:
            fn_71009acd24(self, angle, seg, &push, false, false, self->mover->frame, &request, &fell, &fell);
            break;
        case 2:
            if (fn_71009ad000(self, &self->dir, seg, &push, false, false, self->mover->frame, &request, &fell, &fell) &&
                request.action == -1) {
                request = fn_71009ac5f8(reinterpret_cast<UnkMagnetTrackState_ovb0082*>(self));
                f32 x = self->mover->facing.x;
                CVector3D face = {-x, x * 0.0f, x * 0.0f};
                self->mover->vf_0x208(&face);
            }
            break;
        }
        if (refresh)
            request = fn_71009ac5f8(reinterpret_cast<UnkMagnetTrackState_ovb0082*>(self));
    } else {
        request = fn_71009ac5f8(reinterpret_cast<UnkMagnetTrackState_ovb0082*>(self));
    }
    return CAnimationComponent_SendActionRequestRecordToTrack(
        self->owner->animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
}
