// Static initialiser of an enum-type registration: builds the enum info object for
// "base::reflection::ECollectionAccessMode", registers its destructor with atexit and adds it to the registry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkTUInit.h"
#include "base/reflection/TypeObject.h"

#define HIDDEN __attribute__((visibility("hidden")))

using base::global::CStrId;

namespace base::reflection { enum class ECollectionAccessMode : s32; }
template <> u8 base::reflection::TypeObject<base::reflection::ECollectionAccessMode, u8[]>::object[] asm("g_unk_7101d5a330");
extern u8 g_unk_7101d5a448[];

void fn_71000982c4(void*);
void fn_7100098410(void* obj, CStrId* name, void (*fn)(void*), void* a);

void RegisterECollectionAccessModeEnum() {
    {
        CStrId name("base::reflection::ECollectionAccessMode", true);
        fn_7100098410(base::reflection::TypeObject<base::reflection::ECollectionAccessMode, u8[]>::object, &name, fn_71000982c4, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, base::reflection::TypeObject<base::reflection::ECollectionAccessMode, u8[]>::object, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d5a448, base::reflection::TypeObject<base::reflection::ECollectionAccessMode, u8[]>::object);
}
