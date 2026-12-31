// CCharClassModifyBumpedActionTrack unit: the class getter and the reflection's default constructor, four empty
// string ids on the track root (the layout as game/UnkRootFourIds.h spells it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/reflection/ReflectedClass.h"
#include "game/UnkRootFourIds.h"
#include "reflected/CCharClassModifyBumpedActionTrack.h"
#include "types.h"

// The class's description, getter and dynamic getter, as tools/gen_reflection.py writes them; the unit's functions
// below use the getter's result, which the compiler folds to the class object.
struct CCharClassModifyBumpedActionTrack::refl_Description : base::reflection::ClassDescription {
    static constexpr u64 size = sizeof(CCharClassModifyBumpedActionTrack);
    static constexpr auto equals = &refl_Equals;
    static constexpr auto hash = &refl_Hash;
    static constexpr auto type_of = &refl_TypeOf;
    static constexpr auto construct = &refl_Construct;
    static constexpr auto copy_construct = &refl_CopyConstruct;
    static constexpr auto move_construct = &refl_MoveConstruct;
    static constexpr auto destroy = &refl_Destroy;
};
DREAD_REFLECTED_DECLARED_CLASS(CCharClassModifyBumpedActionTrack, base::global::timeline::CTrack);
const base::reflection::CClass* CCharClassModifyBumpedActionTrack::refl_GetDynamicClass() const { return refl_GetClass(); }

void CCharClassModifyBumpedActionTrack::refl_Construct(void* obj) {
    new (obj) UnkRootFourIds(reinterpret_cast<UnkClass*>(const_cast<base::reflection::CClass*>(refl_GetClass())));
}
