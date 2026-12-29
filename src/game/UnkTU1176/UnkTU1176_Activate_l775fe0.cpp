// Unit 1176 (CCentralUnitComponent): saves the central unit, drops its deferred-set registration and, in
// mode 6, resets every linked door lock and opens the unit's own door (or its central door's stay-opened
// state).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkResolvedLink.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "types.h"

using base::global::CStrId;

struct UnkCentralUnit_b49;
struct UnkCentralUnitDoor_b46a2;
struct UnkDoorCentral_A4_b76;
void CDoorCentralUnitLifeComponent_SetStayOpened(UnkDoorCentral_A4_b76* self);

struct UnkCentralUnit_l775fe0 {
    u8 pad_0x0[0x4f8];
    UnkResolvedLink<UnkWeakTarget> door;    // 0x4f8
    u8 pad_0x538[0x638 - 0x538];
    bool has_locks;                         // 0x638
    u8 pad_0x639[0x640 - 0x639];
    UnkResolvedLink<UnkWeakTarget>* locks;  // 0x640
    u32 lock_count;                         // 0x648
    u8 pad_0x64c[0x7c8 - 0x64c];
    base::DeferredSet<void>* registered;    // 0x7c8
};

static inline void SetLockState(UnkDoorLock* lock, u32 state, CStrId id) {
    fn_71008d564c(lock, state, &id);
}

void fn_7100775fe0(UnkCentralUnit_l775fe0* self, s32 mode) {
    fn_71007717c0(reinterpret_cast<UnkCentralUnit_b49*>(self));
    if (self->registered) {
        fn_71004f3ea4(self->registered, &self->registered);
        self->registered = nullptr;
    }
    if (mode != 6)
        return;
    if (self->has_locks) {
        UnkResolvedLink<UnkWeakTarget>* end = self->locks + self->lock_count;
        for (UnkResolvedLink<UnkWeakTarget>* link = self->locks; link != end; ++link) {
            if (UnkWeakTarget* target = link->Target()) {
                if (UnkDoorLock* lock = fn_71002af860(target))
                    SetLockState(lock, 0, base::global::CStrId::Empty());
            }
        }
    }
    if (self->door.Target()) {
        if (UnkCentralUnitDoor_b46a2* central = fn_71004056fc(self->door.Target())) {
            CDoorCentralUnitLifeComponent_SetStayOpened(reinterpret_cast<UnkDoorCentral_A4_b76*>(central));
        } else if (UnkDoorLock* door = fn_71002af860(self->door.Target())) {
            OpenDoorUnlessOpen(door);
        }
    }
}
