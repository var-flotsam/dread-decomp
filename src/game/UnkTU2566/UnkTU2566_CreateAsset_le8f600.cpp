// Unit 2566 (minimap): creates the minimap data or map definition object named by a type id: the class must be a kind of
// base::core::CAsset with a constructor; a block of its size is allocated and constructed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU2564.h"
#include "types.h"

using base::reflection::CClass;

void* fn_7100e8f600(void* self, const void* const* typeId, u32 flags) {
    const CClass* desc;
    const void* id = *typeId;
    if (id != *reinterpret_cast<const void* const*>(g_unk_71727c4670)) {
        if (id != *reinterpret_cast<const void* const*>(g_unk_71727c83d8))
            return nullptr;
        desc = fn_7100e66250();
    } else {
        desc = fn_7100e31c70();
    }
    void* obj = nullptr;
    if (fn_710009d50c(desc, fn_7100016894()) && desc->m_construct) {
        obj = GetDefaultAllocator()->Allocate(desc->m_size, 8, flags);
        if (obj)
            reinterpret_cast<void (*)(void*)>(desc->m_construct)(obj);
    }
    return obj;
}
