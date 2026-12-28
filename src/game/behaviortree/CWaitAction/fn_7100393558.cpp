// Constructor: runs the base constructor, sets the derived vtable and a default 1.0 scale, builds
// three empty string ids (at 0x30, 0x38, 0x40) and clears the following state before calling the
// object's own virtual slot 3 (a tail call).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBehaviorTree.h"
#include "game/UnkTU0.h"
#include "game/behaviortree/CWaitAction.h"
#include "types.h"

struct UnkSelf_393558 : UnkBehaviorTreeNodeBase {
    f32 field_0x2c;
    u8 id_0x30[8];
    u8 id_0x38[8];
    u8 id_0x40[8];
    u8 field_0x48[11];

    UnkSelf_393558* vf_0x18() { return reinterpret_cast<UnkSelf_393558* (*)(UnkSelf_393558*)>(vtable[3])(this); }
};

UnkSelf_393558* fn_7100393558(UnkSelf_393558* self) {
    fn_7100393e68(self);
    self->vtable = g_unk_7101a26cb0 + 2;
    self->field_0x2c = 1.0f;
    CStrId_Construct(self->id_0x30, "", true);
    CStrId_Construct(self->id_0x38, "", true);
    CStrId_Construct(self->id_0x40, "", true);
    __builtin_memset(self->field_0x48, 0, 11);
    return self->vf_0x18();
}
