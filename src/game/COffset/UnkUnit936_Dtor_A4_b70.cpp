// Unit 936's (tools/tu_map.py; hint COffset) destructor of a class with vtable 0x7101a561c8: two arrays of
// owned objects (game_s2/UnkOwnedList.h's UnkOwnedPtr) at +0x798 and +0x770, the members at +0x638
// (fn_71006241c4) and +0x510 (fn_710060a5c8), then the base's destructor fn_7100416e80.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/CCharClassBehaviorTreeAIComponent.h"
#include "game/UnkTU936.h"
#include "game_s2/UnkOwnedList.h"
#include "reflected/CCharClassNailongAIComponent.h"
#include "types.h"

char* fn_71006241c4(char* p0);  // as src/lifted/ defines it
void fn_710060a5c8(char* self);  // a base::refl_Dtor instance in src/clones/clones_02.cpp
struct UnkStruct_7100416e80;

struct UnkUnit936Dtor_A4_b70;

template <>
struct base::UnkDtorTraits<UnkUnit936Dtor_A4_b70> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a561c8); }
    static void base(char* self) { fn_7100416e80(reinterpret_cast<UnkStruct_7100416e80*>(self)); }
};

template <auto Member>
struct UnkUnit936Owned_A4_b70 {
    static void Release(char* self) {
        auto* array = &(reinterpret_cast<CCharClassNailongAIComponent*>(self)->*Member);
        reinterpret_cast<base::global::CRntVector<UnkOwnedPtr>*>(array)->Free();
    }
};

struct UnkUnit936Members_A4_b70 {
    static void Release(char* self) {
        auto* component = reinterpret_cast<CCharClassNailongAIComponent*>(self);
        fn_71006241c4(reinterpret_cast<char*>(&component->oNailuggerAcidBallsAttackDef));
        fn_710060a5c8(reinterpret_cast<char*>(&component->oNailongThornsAttackDef));
    }
};

__attribute__((flatten)) void fn_7100614f0c(char* self) {
    base::refl_Dtor<UnkUnit936Dtor_A4_b70, UnkUnit936Owned_A4_b70<&CCharClassNailongAIComponent::tLaunchConfig>,
                    UnkUnit936Owned_A4_b70<&CCharClassNailongAIComponent::tShootDCBones>, UnkUnit936Members_A4_b70>(
        self);
}
