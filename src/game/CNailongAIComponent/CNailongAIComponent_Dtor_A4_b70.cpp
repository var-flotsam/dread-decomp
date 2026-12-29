// CNailongAIComponent's unit (tools/tu_map.py unit 937): the component's destructor (vtable 0x7101a562b0):
// arrays of string ids at +0x14898 and +0x14848 and of id records at +0x14870, a refcounted pointer at +0x14830, a callback
// list (base::UnkCallbackListShort) at +0x147e8, the members at +0x14760 (fn_7100624974, a
// refl_LinkedDtor instance in src/clones/clones_02.cpp) and +0x146c8 (fn_710060b114), then the base's
// destructor fn_7100369380.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/UnkTU341.h"
#include "reflected/CNailongAIComponent.h"
#include "types.h"

extern void* g_unk_7101a562b0[];
void fn_7100624974(char* self);
struct UnkAttack_710060b114;
void fn_710060b114(UnkAttack_710060b114* self);  // as src/game/CNailongThornsAttack/fn_710060b114.cpp defines it

struct UnkNailongDtor_A4_b70;

template <>
struct base::UnkDtorTraits<UnkNailongDtor_A4_b70> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a562b0); }
    static void base(char* self) { fn_7100369380(self); }
};

template <>
struct base::UnkCallbackTraits<UnkNailongDtor_A4_b70> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a20950); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a20998); }
};

// A string id and 0x10 bytes of plain data.
struct UnkNailongIdRecord_A4_b70 {
    base::UnkStrIdMember id;
    u8 field_0x8[0x10];
};

template <class T, u32 Offset>
struct UnkNailongIds_A4_b70 {
    static void Release(char* self) { reinterpret_cast<base::global::CRntVector<T>*>(self + Offset)->Free(); }
};

struct UnkNailongList_A4_b70 {
    static void Release(char* self) {
        auto* path = &reinterpret_cast<CNailongAIComponent*>(self)->wpPatrolPath;
        reinterpret_cast<base::UnkCallbackListShort<UnkNailongDtor_A4_b70>*>(path)->~UnkCallbackListShort();
    }
};

struct UnkNailongAttacks_A4_b70 {
    char pad_0x0[0x146c8];
    char field_0x146c8[0x98];
    char field_0x14760[0x88];
};

struct UnkNailongMembers_A4_b70 {
    static void Release(char* self) {
        auto* attacks = reinterpret_cast<UnkNailongAttacks_A4_b70*>(self);
        fn_7100624974(attacks->field_0x14760);
        fn_710060b114(reinterpret_cast<UnkAttack_710060b114*>(attacks->field_0x146c8));
    }
};

__attribute__((flatten)) void fn_710061fb68(char* self) {
    base::refl_Dtor<UnkNailongDtor_A4_b70, UnkNailongIds_A4_b70<base::UnkStrIdMember, 0x14898>, UnkNailongIds_A4_b70<UnkNailongIdRecord_A4_b70, 0x14870>,
                    UnkNailongIds_A4_b70<base::UnkStrIdMember, 0x14848>, base::UnkRefPtrAt<0x14830>, UnkNailongList_A4_b70,
                    UnkNailongMembers_A4_b70>(self);
}
