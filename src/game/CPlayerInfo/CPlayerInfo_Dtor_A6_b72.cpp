// CPlayerInfo unit (tools/tu_map.py): a copy of fn_7100514880 (CEmmyPatrolAction_Dtor_A3_b68.cpp) for another
// class without a base destructor call (vtable 0x7101caa4b0): string id at +8 and, at +0x10, a base::global::CRntVector of
// 0x10-byte polymorphic elements.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/CPlayerInfo.h"
#include "types.h"

struct UnkPlayerInfoElem_A6_b72 {
    virtual ~UnkPlayerInfoElem_A6_b72();
    void* field_0x8;
};

struct UnkPlayerInfoDtor_A6_b72 {
    void** vtable;
    base::UnkStrIdMember field_0x8;
    base::global::CRntVector<UnkPlayerInfoElem_A6_b72> field_0x10;
};

template <>
struct base::UnkDtorTraits<UnkPlayerInfoDtor_A6_b72> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101caa4b0); }
};

struct UnkPlayerInfoVector_A6_b72 {
    static void Release(char* self) {
        reinterpret_cast<UnkPlayerInfoDtor_A6_b72*>(self)->field_0x10.Free();
    }
};

__attribute__((flatten)) void fn_7100f0f698(char* self) {
    base::refl_DtorNoBase<UnkPlayerInfoDtor_A6_b72, UnkPlayerInfoVector_A6_b72, base::UnkStrIdAt<0x8>>(self);
}
