// Unit 112 (the tunable manager): the unit's static initialiser. The header ids and function records,
// base::tunable::CTunableManager's reflected types, the tunables resource type and the config file paths.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkResType.h"
#include "base/UnkStrIdPathPair.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "game/UnkTU112.h"
#include "game/UnkTUInit.h"
#include "types.h"

// The shared helpers see a reflected type through the placeholder layout (UnkReflType).
static inline UnkReflType* AsUnk(base::reflection::CType* t) { return reinterpret_cast<UnkReflType*>(t); }

// The unit's data: the header ids, two more ids, the config and tunables file paths, the function
// records and the tunables resource type.
struct UnkTU112Data {
    CStrId sources;
    CStrId binaries;     // 0x8
    CStrId id_0x10;      // 0x10
    CStrId separator;    // 0x18
    UnkStrIdPathPair paths[7];  // 0x20
    UnkFnRecord fns[3];         // 0x90
    UnkResType tunables;        // 0x120
};
static_assert(__builtin_offsetof(UnkTU112Data, paths) == 0x20, "");
static_assert(__builtin_offsetof(UnkTU112Data, fns) == 0x90, "");
static_assert(__builtin_offsetof(UnkTU112Data, tunables) == 0x120, "");
extern UnkTU112Data g_unk_710b3726e8 __attribute__((visibility("hidden")));

extern const char g_unk_71015abdba[] __attribute__((visibility("hidden")));

// base::tunable::CTunableManager
void fn_7100139694(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(),
                   void* b);  // refl_InitClass
void fn_71001395b8();
extern char g_unk_710b371d98;
extern char g_unk_710b371d99;
extern char g_unk_710b371d9a;
extern char g_unk_710b371d9b;
const base::reflection::CType* fn_71001397dc();  // refl_GetType<CTunableManager*>
const base::reflection::CType* fn_71001398b8();  // refl_GetType<...::TElementIterator>
const base::reflection::CType* fn_7100139994();  // refl_GetType<...::TElementConstIterator>

// The vector's key element value types.
extern UnkReflType g_unk_710b371da0;
void fn_7100139df4(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100139a70();
extern char g_unk_710b371ed8;
extern char g_unk_710b371ed9;
const base::reflection::CType* fn_7100139f78();  // refl_GetType<...::TKeyElementIterator>

extern UnkReflType g_unk_710b371ee0;
void fn_710013a3d8(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_710013a054();
extern char g_unk_710b372018;
extern char g_unk_710b372019;
const base::reflection::CType* fn_710013a55c();  // refl_GetType<...::TKeyElementConstIterator>

// base::global::CRntVector<base::tunable::CTunableManager*>
extern UnkReflType g_unk_710b372020;
void fn_710013a638(UnkReflType* self, const CStrId& name, void* a, void* b);
extern char g_unk_710b372190;

static inline void InitId(CStrId& id, const char* name) {
    new (&id) CStrId(name, true);
    fn_7100000250(CStrId_Destroy, &id, &g_unk_7101a19000);
}

static inline void InitPath(UnkStrIdPathPair& path, const char* name) {
    fn_710008d680(reinterpret_cast<UnkStrPair_0x10*>(&path), name);
    fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_710008d8e8), &path, &g_unk_7101a19000);
}

void fn_7100140400() {
    UnkTU112Data& tu = g_unk_710b3726e8;
    InitId(tu.sources, "sources");
    InitId(tu.binaries, "binaries");
    InitRecord(tu.fns[0], fn_710000cf00);
    InitRecord(tu.fns[1], fn_710000d470);
    InitRecord(tu.fns[2], fn_710000d4f4);

    InitClass(AsUnk(&g_unk_710b371c60),"base::tunable::CTunableManager", fn_7100139694, fn_71001395b8);
    fn_710009ec00(&g_unk_710b371d98, &g_unk_710b371c60);
    fn_710009ec00(&g_unk_710b371d99, refl_TypeOf<fn_71001397dc>());
    fn_710009ec00(&g_unk_710b371d9a, refl_TypeOf<fn_71001398b8>());
    fn_710009ec00(&g_unk_710b371d9b, refl_TypeOf<fn_7100139994>());
    InitClass(&g_unk_710b371da0,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<base::tunable::CTunableManager*>>::"
              "TKeyElementIterator::value_type",
              fn_7100139df4, fn_7100139a70, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_710b371ed8, &g_unk_710b371da0);
    fn_710009ec00(&g_unk_710b371ed9, refl_TypeOf<fn_7100139f78>());
    InitClass(&g_unk_710b371ee0,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<base::tunable::CTunableManager*>>::"
              "TKeyElementConstIterator::value_type",
              fn_710013a3d8, fn_710013a054, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_710b372018, &g_unk_710b371ee0);
    fn_710009ec00(&g_unk_710b372019, refl_TypeOf<fn_710013a55c>());
    InitCollection(&g_unk_710b372020, "base::global::CRntVector<base::tunable::CTunableManager*>",
                   fn_710013a638);
    fn_710009ec00(&g_unk_710b372190, &g_unk_710b372020);

    InitId(tu.id_0x10, g_unk_71015abdba);
    InitId(tu.separator, "; ======\r\n");
    {
        UnkResFormat format;
        const char* sources[] = {".tunda"};
        fn_7100004578(&format, "base::tunable::CTunableManager", ".btunda", sources, 1);
        fn_7100004698(&tu.tunables, "tunables", &format, 1);
        fn_7100004a44(&format);
    }
    fn_7100000250(fn_7100004b94, &tu.tunables, &g_unk_7101a19000);
    InitPath(tu.paths[0], "rom:config.ini");
    InitPath(tu.paths[1], "rom:../win/config.ini");
    InitPath(tu.paths[2], "rom:../nx/config.ini");
    InitPath(tu.paths[3], "sources:system/tunables/tunables.tunda");
    InitPath(tu.paths[4], "rom:system/tunables/tunables.btunda");
    InitPath(tu.paths[5], "rom:../win/system/tunables/tunables.btunda");
    InitPath(tu.paths[6], "rom:../nx/system/tunables/tunables.btunda");
}
