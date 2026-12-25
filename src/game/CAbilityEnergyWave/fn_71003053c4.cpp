// Resets the three special-burst rocket ball effects on the object at +0x280 of the owner's owner
// (looked up by the hash of their names), then, when the handle at +0x400 is still current (its
// serial at +0x8 equals the one at +0x408, which is not -1), runs fn_7100072328 on its target with
// 0.2 and 0 and clears the handle (copies the null handle). Its callers pass an empty tag and a false flag, which
// it does not read.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CFXComponent.h"
#include "game/UnkTU50.h"
#include "game/CAbilityLayout.h"
#include "types.h"

struct UnkObject;

// The actor's object at +0x280: the world the effects are in.
struct UnkOwnerObject_3053c4 {
    u8 pad_0x0[0x280];
    UnkObject* field_0x280;
};

struct UnkWorld;

void fn_71003053c4(CAbilityEnergyWave* self, UnkNoArg, bool) {
    fn_710114fe8c(reinterpret_cast<UnkWorld*>(self->component->Owner<UnkOwnerObject_3053c4>()->field_0x280),
                  StringCrc64("specialburst_rocketball", 23), 0, 0);
    fn_710114fe8c(reinterpret_cast<UnkWorld*>(self->component->Owner<UnkOwnerObject_3053c4>()->field_0x280),
                  StringCrc64("specialburst_rocketballcenter", 29), 0,
                  0);
    fn_710114fe8c(reinterpret_cast<UnkWorld*>(self->component->Owner<UnkOwnerObject_3053c4>()->field_0x280),
                  StringCrc64("specialburst_rocketballcharging", 31), 0,
                  0);
    UnkEnergyWaveHandle* handle = &self->handle;
    if (handle->target && handle->target->serial == handle->serial && handle->serial != ~0ull &&
        handle->target->object) {
        fn_7100072328(handle->target->object, 0.2f, 0.0f);
        // The null handle, declared as game/UnkTU50.h's UnkHandle.
        *handle = reinterpret_cast<const UnkEnergyWaveHandle&>(g_unk_7101d586c0);
    }
}
