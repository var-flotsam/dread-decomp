// CSpitclawkAIComponent's unit (tools/tu_map.py unit 1067): the destructor of a class with vtable
// 0x7101a664a0 and no base destructor: path ids (CFilePathStrId's pool) at +0x1d8, +0x150 and +0x148,
// string ids at +0x1b0 and +0x138, a refcounted pointer at +0x188, a runtime string at +0x158
// (fn_710007ecd4), then the member at +8 (fn_71008c1558).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "game/CSpitclawkAIComponent.h"
#include "game/UnkTU1370.h"
#include "types.h"

struct UnkBase_71003cc474;

struct UnkSpitclawkDtor_A4_b70;

template <>
struct base::UnkDtorTraits<UnkSpitclawkDtor_A4_b70> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a664a0); }
};

template <u32 Offset>
using UnkSpitclawkPathAt_A4_b70 = base::UnkMemberAt<base::UnkStrIdMemberOf<g_file_path_pool>, Offset>;

struct UnkSpitclawkObject_A4_b70 {
    u8 pad_0x0[0x8];
    u8 field_0x8[0x100];
    u8 pad_0x108[0x50];
    base::global::CRntString field_0x158;
};
static_assert(__builtin_offsetof(UnkSpitclawkObject_A4_b70, field_0x158) == 0x158, "layout");

struct UnkSpitclawkString_A4_b70 {
    static void Release(char* self) {
        CRntString_Destroy(&reinterpret_cast<UnkSpitclawkObject_A4_b70*>(self)->field_0x158);
    }
};

struct UnkSpitclawkBase_A4_b70 {
    static void Release(char* self) {
        fn_71008c1558(
            reinterpret_cast<UnkBase_71003cc474*>(reinterpret_cast<UnkSpitclawkObject_A4_b70*>(self)->field_0x8));
    }
};

__attribute__((flatten)) void fn_71006c9404(char* self) {
    base::refl_DtorNoBase<UnkSpitclawkDtor_A4_b70, UnkSpitclawkPathAt_A4_b70<0x1d8>, base::UnkStrIdAt<0x1b0>,
                          base::UnkRefPtrAt<0x188>, UnkSpitclawkString_A4_b70, UnkSpitclawkPathAt_A4_b70<0x150>,
                          UnkSpitclawkPathAt_A4_b70<0x148>, base::UnkStrIdAt<0x138>, UnkSpitclawkBase_A4_b70>(self);
}
