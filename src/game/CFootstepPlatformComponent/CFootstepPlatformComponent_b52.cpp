// CFootstepPlatformComponent (unit 1255): the constructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CComponent.h"
#include "game/CFootstepPlatformComponent.h"
#include "game/UnkLinkBuild_7101a33fa0.h"
#include "types.h"

using base::global::CStrId;

struct UnkStateObject;

struct UnkFootstepPlatformComponent {
    void** vtable;
    u8 unk_0x8[0x38];
    void** vtable_0x40;
    UnkLink_7101a33fa0 list_a;  // 0x48
    UnkLink_7101a33fa0 list_b;  // 0x88
    bool field_0xc8;
    u32 field_0xcc;
    bool field_0xd0;
    f32 field_0xd4;
    f32 field_0xd8;
    CStrId id_a;  // 0xe0
    CStrId id_b;  // 0xe8
};

void fn_71007e7794(UnkFootstepPlatformComponent* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101a73a70 + 2;
    self->vtable_0x40 = g_unk_7101a73a70 + 0x34;
    BuildLink_7101a33fa0(&self->list_a);
    BuildLink_7101a33fa0(&self->list_b);
    self->field_0xc8 = false;
    self->field_0xcc = 0;
    self->field_0xd0 = false;
    self->field_0xd4 = 0.0f;
    self->field_0xd8 = 1.5f;
    new (&self->id_a) CStrId(base::global::CStrId::Empty());
    new (&self->id_b) CStrId(base::global::CStrId::Empty());
}
