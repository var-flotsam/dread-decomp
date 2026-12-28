// CCharClassBigkranXSpitAttack's unit (the name from reflection): the destructor (and its deleting form) of
// the class with vtable 0x7101a312d0: the string id at +0x170 (released as base::file::UnkDeviceName, decrement
// and test in two steps), the array at +0x148 freed, then the base destructor fn_7100364430.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CDeviceQueue.h"
#include "base/global/CRntVector.h"
#include "game/CCharClassAttack.h"
#include "game/CCharClassBigkranXSpitAttack.h"
#include "game/UnkComponent.h"
#include "types.h"

struct UnkSpitAttack_A2_b70 : UnkBaseComponent {
    u8 pad_0x40[0x108];
    base::global::CRntVector<u32> list;  // 0x148
    base::file::UnkDeviceName name;   // 0x170
};
static_assert(__builtin_offsetof(UnkSpitAttack_A2_b70, name) == 0x170, "UnkSpitAttack_A2_b70 layout");

static inline void Destroy_A2_b70(UnkSpitAttack_A2_b70* self) {
    self->vtable = g_unk_7101a312d0 + 2;
    self->name.base::global::CStrId::~CStrId();
    self->list.Free();
    fn_7100364430(self);
}

void CCharClassBigkranXSpitAttack_Destroy(UnkSpitAttack_A2_b70* self) {
    Destroy_A2_b70(self);
}

void CCharClassBigkranXSpitAttack_DestroyAndDelete(UnkSpitAttack_A2_b70* self) {
    Destroy_A2_b70(self);
    operator delete(self);
}
