// Unit 2565 (tools/tu_map.py): the getter of the reflected property "aGridCellBlocks": the block ids of the
// grid cells the object at +8 lists, as a vector in a reflected value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/CTypedValue.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGridCells.h"
#include "types.h"

using base::global::CRntVector;

namespace base::reflection {
struct FunctionArguments;
}

extern char g_type_CRntVector_unsigned[];  // the type object of CRntVector<unsigned int>

struct UnkGridCellsRef_le7c6fc {
    void* field_0x0;
    UnkGridCells* object;  // 0x8
};

base::reflection::CTypedValue fn_7100e7c6fc(void* data, void* object, base::reflection::FunctionArguments* args) {
    CRntVector<u32> blocks = static_cast<UnkGridCellsRef_le7c6fc*>(object)->object->GetBlocks();
    base::reflection::CTypedValue value;
    value.data = nullptr;
    value.type = nullptr;
    value.alloc_flags = 2;
    fn_71000a18d4(&value, reinterpret_cast<const base::reflection::CType*>(g_type_CRntVector_unsigned), &blocks, false);
    blocks.Free();
    return value;
}
