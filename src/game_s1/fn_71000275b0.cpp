// The static initialiser of base::core::CAssetLink's unit (helpers in game/UnkTUInit.h): the header ids in the
// other order, the class, and its converters from string ids and strings and to strings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkTU32.h"
#include "game/UnkTUInit.h"

// The header ids built the other way round ("sources" first, no word stored).
struct UnkTUIdsRev {
    CStrId sources;
    CStrId binaries;
};

static inline void InitIdsRev(UnkTUIdsRev& h) {
    new (&h.sources) CStrId("sources", true);
    fn_7100000250(CStrId_Destroy, &h.sources, &g_unk_7101a19000);
    new (&h.binaries) CStrId("binaries", true);
    fn_7100000250(CStrId_Destroy, &h.binaries, &g_unk_7101a19000);
}

extern UnkTUIdsRev g_unk_7101d4ee10 __attribute__((visibility("hidden")));
extern char g_unk_7101d4ed88;
extern base::reflection::TypeConverter g_unk_7101d4ed90;
extern base::reflection::TypeConverter g_unk_7101d4edb0;
extern base::reflection::TypeConverter g_unk_7101d4edd0;
void fn_7100026500(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_71000262b8();
void* AssignAssetLinkFromPathText(void*, void*);
void* CopyAssignAssetLink(void*, void*);
void fn_7100026cf8(void* dst, const void* src) __attribute__((visibility("hidden")));

void InitCAssetLinkStatics() {
    InitIdsRev(g_unk_7101d4ee10);
    InitClass(&reinterpret_cast<UnkReflType&>(g_type_base_core_CAssetLink), "base::core::CAssetLink", fn_7100026500,
              fn_71000262b8);
    fn_710009ec00(&g_unk_7101d4ed88, &reinterpret_cast<UnkReflType&>(g_type_base_core_CAssetLink));
    InitConverterFrom(g_unk_7101d4ed90, &reinterpret_cast<UnkReflType&>(g_type_base_core_CAssetLink), refl_TypeOf<base::reflection::ValueType<base::global::CRntString>>,
                      reinterpret_cast<base::reflection::TypeConverter::Function>(&AssignAssetLinkFromPathText));
    InitConverterFrom(g_unk_7101d4edb0, &reinterpret_cast<UnkReflType&>(g_type_base_core_CAssetLink), refl_TypeOf<base::reflection::ValueType<base::global::CStrId>>,
                      reinterpret_cast<base::reflection::TypeConverter::Function>(&CopyAssignAssetLink));
    InitConverterTo(g_unk_7101d4edd0, &reinterpret_cast<UnkReflType&>(g_type_base_core_CAssetLink), refl_TypeOf<base::reflection::ValueType<base::global::CRntString>>,
                    fn_7100026cf8);
}
