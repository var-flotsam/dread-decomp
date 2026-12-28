// An object's weak handle, created on first use, and a setter making the weak reference at 0x398
// refer to another object's handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraComponent.h"
#include "game/UnkTU2523.h"
#include "game/UnkWeakRef398.h"
#include "game/UnkWeakRefAt.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCameraComponent.h"

WeakHandle* fn_7100d78378(UnkWeakTarget* self) { return GetWeakHandle(self); }

void AssignWeakHandleAt0x398(UnkWeakRef398* self, UnkWeakTarget* other) {
    WeakHandle* handle = other ? GetWeakHandle(other) : nullptr;
    AssignRef(&self->field_0x398, handle);
}

template <>
struct UnkWeakRefAt<0> {
    WeakHandle* ref;
};

template <u32 Offset>
static inline void SetWeakRef(UnkWeakRefAt<Offset>* self, UnkWeakTarget* other) {
    WeakHandle* handle = other ? GetWeakHandle(other) : nullptr;
    AssignRef(&self->ref, handle);
}

void SetWeakHandleRefAt0x18(UnkWeakRefAt<0x18>* self, UnkWeakTarget* other) { SetWeakRef(self, other); }
void fn_710086f0e0(UnkWeakRefAt<0x200>* self, UnkWeakTarget* other) { SetWeakRef(self, other); }
void SetWeakRefAt0ToObjectHandle(UnkWeakRefAt<0>* self, UnkWeakTarget* other) { SetWeakRef(self, other); }

void fn_71010e6038(CCameraComponent* self, UnkWeakTarget* other) {
    WeakHandle* handle = other ? GetWeakHandle(other) : nullptr;
    AssignRef(&self->previous_camera_collision, handle);
}

void fn_71010e6158(CCameraComponent* self, UnkWeakTarget* other) {
    WeakHandle* handle = other ? GetWeakHandle(other) : nullptr;
    AssignRef(&self->camera_collision, handle);
}
