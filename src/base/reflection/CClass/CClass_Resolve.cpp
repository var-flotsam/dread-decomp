// From the base::reflection::CClass unit: a pass over one class descriptor once every type is
// registered. It runs the registry's hook at +0x178 (g_unk_7101d4c8d0) on the class when one is
// set, then hands each entry of the two arrays (0xb0-byte entries at +0xe8, the functions, 0xb8
// bytes each, at +0x110) with the class to fn_71000e7420 and fn_710009ad4c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVersionRegistry.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CFunction;
using base::reflection::CVariable;

struct UnkReflClassFunction;

// Hands each attribute of the field to the handler registered for its key (src/game/UnkTU85/UnkTU85_Field_ovb0221.cpp).
void fn_71000e7420(CVariable* self, CClass* owner);
void fn_710009ad4c(UnkReflClassFunction* self, CClass* owner);

void fn_7100096f30(CClass* self) {
    void (*hook)(CClass*) = reinterpret_cast<void (*)(CClass*)>(g_unk_7101d4c8d0->field_0x178);
    if (hook)
        hook(self);
    CVariable* entries = self->m_fields.values;
    for (CVariable* it = entries, *end = entries + self->m_fields.count; it != end; ++it)
        fn_71000e7420(it, self);
    CFunction* functions = self->m_functions.values;
    for (CFunction* it = functions, *end = functions + self->m_functions.count; it != end; ++it)
        fn_710009ad4c(reinterpret_cast<UnkReflClassFunction*>(it), self);
}

// Hands each entry of the array at +0xe8 to fn_71000e82a8 with a null second argument.
struct UnkElem_0xb0;  // the entry, as src/engine/render/anim/CSkeletalAnimTree/fn_710014be78.cpp names it
void fn_7100097c84(CClass* self) {
    CVariable* entries = self->m_fields.values;
    for (CVariable* it = entries, *end = entries + self->m_fields.count; it != end; ++it)
        fn_71000e82a8(reinterpret_cast<UnkElem_0xb0*>(it), nullptr);
}
