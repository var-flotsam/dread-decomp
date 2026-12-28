// CGrappleBeamComponent (unit of tools/tu_map.py hint CGrappleBeamComponent): attaching the beam to a
// grapple point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkGrappleBeamComponent {
    u8 unk_0x0[0x548];
    WeakHandle* point;  // 0x548
};

typedef void (*UnkGrappleNotify)(UnkWeakTarget* target, UnkGrappleBeamComponent* beam);

// Remembers the point (through its weak handle) and, while it is alive, tells it (vtable slot 0x198).
void CGrappleBeamComponent_StoreTargetHandleAndNotifyTarget(UnkGrappleBeamComponent* self, UnkWeakTarget* point) {
    WeakHandle* handle = GetWeakHandle(point);
    AssignRef(&self->point, handle);
    if (handle && handle->target) {
        UnkWeakTarget* target = handle->target;
        (*reinterpret_cast<UnkGrappleNotify**>(target))[0x198 / 8](target, self);
    }
}
