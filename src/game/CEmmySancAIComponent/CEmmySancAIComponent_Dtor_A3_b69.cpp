// CEmmySancAIComponent's unit (tools/tu_map.py unit 793): the component's destructor (vtable 0x7101a46180):
// two callback lists (base::UnkCallbackListShort) at +0x2a770 and +0x2a730, an array of 0x40-byte
// polymorphic elements at +0x2a700, then the base's destructor fn_710053f510.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/CEmmySancAIComponent.h"
#include "game/UnkTU341.h"
#include "game/UnkTU811.h"
#include "game/UnkEmmyAIComponent.h"
#include "reflected/CEmmySancAIComponent.h"
#include "types.h"

// As src/game/CEmmyCaveAIComponent/fn_71004f0428.cpp declares it.
struct UnkEmmyAIComponent;

struct UnkSancDtor_A3_b69;

template <>
struct base::UnkDtorTraits<UnkSancDtor_A3_b69> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a46180); }
    static void base(char* self) { fn_710053f510(reinterpret_cast<UnkEmmyAIComponent*>(self)); }
};

template <>
struct base::UnkCallbackTraits<UnkSancDtor_A3_b69> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a20950); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a20998); }
};

struct UnkSancElem_A3_b69 {
    virtual ~UnkSancElem_A3_b69();
    u8 field_0x8[0x38];
};

template <u32 Offset>
struct UnkSancList_A3_b69 {
    static void Release(char* self) {
        reinterpret_cast<base::UnkCallbackListShort<UnkSancDtor_A3_b69>*>(self + Offset)->~UnkCallbackListShort();
    }
};

struct UnkSancElems_A3_b69 {
    static void Release(char* self) {
        reinterpret_cast<base::global::CRntVector<UnkSancElem_A3_b69>*>(
            &reinterpret_cast<CEmmySancAIComponent*>(self)->tFast4LegTransformationMagnet)
            ->Free();
    }
};

__attribute__((flatten)) void fn_71004ff2cc(char* self) {
    base::refl_Dtor<UnkSancDtor_A3_b69, UnkSancList_A3_b69<0x2a770>, UnkSancList_A3_b69<0x2a730>,
                    UnkSancElems_A3_b69>(self);
}
