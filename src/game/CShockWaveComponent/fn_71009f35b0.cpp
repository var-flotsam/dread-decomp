// CShockWaveComponent's unit (tools/tu_map.py unit 1505): the constructor of the shock wave description:
// its damage request at 0x8 (fn_71008c0c74), then its flags, ranges, string ids ("shockwave" among them) and limits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNamedRegistry.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CShockWaveComponent.h"
#include "game/UnkShockWaveDesc_l4697e8.h"
#include "game/UnkTU1370.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_71009f35b0(char* raw) {
    UnkShockWaveDesc_l4697e8* self = reinterpret_cast<UnkShockWaveDesc_l4697e8*>(raw);
    self->vtable = &g_unk_7101a2e1e8[2];
    fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(&self->damage));
    self->field_0x108 = false;
    self->kind = 0;
    self->field_0x110 = false;
    self->position.x = 0.0f;
    self->position.y = 0.0f;
    self->position.z = 0.0f;
    self->field_0x120 = false;
    self->radius = 0.0f;
    self->field_0x128 = 6.2831855f;
    self->angle = 0.0f;
    self->field_0x130 = 0.0f;
    self->field_0x134 = 0.0f;
    self->field_0x138 = false;
    new (&self->field_0x140) CStrId(g_empty_text, true);
    self->field_0x148 = false;
    self->field_0x149 = false;
    new (&self->field_0x150) CFilePathStrId(g_empty_text, true);
    CRntString_ConstructFromCString(&self->field_0x158, g_empty_text);
    self->owner = nullptr;
    self->tinted = false;
    static const base::math::CVector4D kInitial = {1.0f, 0.0f, 0.0f, 1.0f};
    self->color = kInitial;
    self->field_0x1a4 = false;
    self->field_0x1a8 = 0.0f;
    new (&self->Name()) CStrId("shockwave", true);
    self->field_0x1b8 = false;
    self->field_0x1c0 = false;
    self->field_0x1c4 = 0.0f;
    self->speed = 0.0f;
    self->direction = 0.0f;
    self->field_0x1d0 = 3.4028235e38f;
    self->field_0x1d4 = -3.4028235e38f;
    new (&self->Path()) CFilePathStrId();
    self->rotation.x = 0.0f;
    self->rotation.y = 0.0f;
    self->rotation.z = 0.0f;
    self->field_0x1f0 = 0.0f;
    self->field_0x1f4 = 0.0f;
    self->field_0x1f8 = 0.0f;
    self->field_0x1fc = false;
    self->field_0x200 = 50.0f;
    self->field_0x204 = false;
    self->field_0x208 = 1.0f;
}
