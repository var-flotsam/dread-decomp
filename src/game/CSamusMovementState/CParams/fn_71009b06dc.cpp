// CSamusMovementState::CParams's unit (tools/tu_map.py): a constructor (the destructor is
// fn_71009b0800): an empty reflected value, two groups of three empty arrays and a flag, cleared
// state and the link at +0x168.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityGhostAura.h"
#include "game/CSamusMovementState/CParams.h"
#include "game/CSamusMovementState/UnkSamusParams_l9b06dc.h"
#include "types.h"

void fn_71009b06dc(UnkSamusParams_l9b06dc* self) {
    self->value.data = nullptr;
    self->value.by_reference = 1;
    self->field_0x10 = 0xf;
    self->value.type = nullptr;
    self->value.alloc_flags = 2;
    self->vtable = &g_unk_7101a87850[2];
    self->field_0x8 = 0;
    for (UnkSamusParamsArrays_l9b06dc& group : self->arrays) {
        for (base::global::CRntVector<void*>& list : group.lists)
            new (&list) base::global::CRntVector<void*>(0xf);
        group.field_0x78 = false;
    }
    self->field_0x148 = 0.0f;
    self->field_0x159 = false;
    self->field_0x150 = nullptr;
    self->field_0x160 = nullptr;
    self->field_0x158 = false;
    self->link_vtable = &g_unk_7101a22d48[2];
    self->field_0x170 = 0;
    self->field_0x178 = 0;
    self->field_0x180 = 0;
    self->field_0x10 = 0xf;
}
