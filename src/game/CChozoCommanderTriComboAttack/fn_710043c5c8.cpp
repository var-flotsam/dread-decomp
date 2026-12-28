// Destructor body: runs the base destructor (fn_710042bb40), then, when the weak handle at +0x78 still has a
// target, hands the target the object at +0x60 (fn_710117b3f0) and drops the handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CChozoCommanderGroundAttack.h"
#include "game/CComponent.h"
#include "game_s2/WeakHandle.h"

struct UnkSelf {
    u8 pad_0x0[0x60];
    u8 field_0x60[0x18];
    WeakHandle* field_0x78;
};

void CChozoCommanderTriComboAttack_Reset(UnkSelf* self) {
    fn_710042bb40(self);
    if (WeakHandle* handle = self->field_0x78) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->field_0x60);
        ResetRef(&self->field_0x78);
    }
}

// The same destructor body in other units, with their own base destructors and the object and
// handle at other offsets.
#include "game/UnkAttack.h"

struct UnkParent;
struct UnkHandleOwner_71010c4230;

template <u32 Offset>
struct UnkHandoffSelf {
    u8 pad_0x0[Offset];
    u8 object[0x18];
    WeakHandle* handle;
};

template <class Base, void (*BaseDtor)(Base*), u32 Offset>
static inline void HandOff(UnkHandoffSelf<Offset>* self) {
    BaseDtor(reinterpret_cast<Base*>(self));
    if (WeakHandle* handle = self->handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->object);
        ResetRef(&self->handle);
    }
}

void fn_71005c5798(UnkHandoffSelf<0x30>* self) { HandOff<UnkAttackBase, fn_71003609b8, 0x30>(self); }
void fn_710060d714(UnkHandoffSelf<0x30>* self) { HandOff<UnkAttackBase, fn_71003609b8, 0x30>(self); }
void fn_71006255b4(UnkHandoffSelf<0x30>* self) { HandOff<UnkAttackBase, fn_71003609b8, 0x30>(self); }
void fn_71007b0408(UnkHandoffSelf<0xc0>* self) { HandOff<UnkHandleOwner_71010c4230, fn_71010c4230, 0xc0>(self); }
void fn_7100899c54(UnkHandoffSelf<0x178>* self) { HandOff<UnkParent, fn_71010c4228, 0x178>(self); }
