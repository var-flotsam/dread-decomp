// msapi::res::CRenderRes's unit: its static initialiser. The header ids, the factory's class link, the
// texture search paths, and the render resource types (models, fx, textures, programs, ...).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "UnkClone.h"
#include "base/UnkAtExit.h"
#include "base/UnkResKey.h"
#include "base/UnkResPathVec.h"
#include "base/UnkResType.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkTUInit.h"
#include "game/msapi/res/CRenderRes.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkResFactory;

// This file's statics (laid out together by the compiler).
struct UnkResStatics {
    CFilePathStrId field_0x0;
    CFilePathStrId field_0x8;
    UnkResPathVec paths;  // 0x10
    UnkResFactory* factory[1];  // 0x38: used by address only
};

// The unit's data: the header, then the statics above.
struct UnkRenderResTU {
    UnkTUHeader header;
    u8 pad_0x18[8];
    UnkResStatics statics;  // 0x20
};
static_assert(__builtin_offsetof(UnkRenderResTU, statics) == 0x20, "");
extern UnkRenderResTU g_unk_716e554380 __attribute__((visibility("hidden")));

// The class's list the factory is linked into.
extern u8 g_unk_716e453ef0;

// Builds a path list from an array of ids (CRenderRes_Data_ovb0076.cpp).
void fn_71001b1478(UnkResPathVec* self, const CFilePathStrId* ids, u64 count, u32 step,
                   base::IAllocator* allocator, u32 flags);

// The path list's destructor (an exit handler; src/base/reflection/CEnumType/fn_7100099468.cpp).
struct UnkIdRecordOwner_0xf0;
using UnkFilePathIdElem = UnkCloneStrIdElem<UnkIdRecordOwner_0xf0, 0, 8, UnkCloneStrIdB<UnkIdRecordOwner_0xf0>>;
void fn_71001b15b4(base::global::CRntVector<UnkFilePathIdElem>* self);

// Four source extensions of a format, kept as a constant table.
struct UnkSourceNames4 {
    const char* names[4];
};
extern const UnkSourceNames4 g_unk_7101a1e588 __attribute__((visibility("hidden")));
extern const UnkSourceNames4 g_unk_7101a1e5a8 __attribute__((visibility("hidden")));

// Builds a resource type of one format and registers its destructor.
static inline void InitResTypeFrom(const UnkResType& type, const char* name, const char* class_name,
                               const char* extension, const char* const* sources, u64 count) {
    {
        UnkResFormat formats[1];
        fn_7100004578(&formats[0], class_name, extension, sources, count);
        fn_7100004698(const_cast<UnkResType*>(&type), name, formats, 1);
        fn_7100004a44(&formats[0]);
    }
    fn_7100000250(fn_7100004b94, const_cast<UnkResType*>(&type), g_unk_7101a19000);
}

// The same with the source extensions given one by one.
template <class... Names>
static inline void InitResType(const UnkResType& type, const char* name, const char* class_name,
                               const char* extension, Names... names) {
    const char* sources[] = {names...};
    InitResTypeFrom(type, name, class_name, extension, sources, sizeof...(Names));
}

// Each resource type's initialiser.
static void InitModels() {
    InitResType(g_unk_716e453ff8, "model", "msapi::res::CModelResource", ".bcmdl", ".cmdl", ".mdl");
}

static void InitFx() {
    InitResType(g_unk_716e454078, "fx", "msapi::res::CParticleSystemResource", ".bcptl", ".cptl");
}

static void InitTextures() {
    UnkSourceNames4 sources = g_unk_7101a1e588;
    InitResTypeFrom(g_unk_716e4540f8, "tex", "msapi::res::CTextureResource", ".bctex", sources.names, 4);
}

static void InitPrograms() {
    UnkSourceNames4 sources = g_unk_7101a1e5a8;
    InitResTypeFrom(g_unk_716e453ef8, "program", "msapi::res::CProgramResource", ".bshdat", sources.names, 4);
}

static void InitMaterials() {
    InitResType(g_unk_716e453f78, "material", "msapi::material::CMaterial", ".bsmat", ".smat", ".imat");
}

static void InitCameraAnims() {
    InitResType(g_unk_716e454178, "canim", "msapi::res::CCameraAnimationResource", ".bccam", ".ccam");
}

static void InitFonts() {
    InitResType(g_unk_716e4541f8, "font", "msapi::res::CFontResource", ".bfont", ".fnt");
}

static void InitGlyphs() {
    InitResType(g_unk_716e454278, "glyphs", "msapi::res::CGlyphTableResource", ".buct", ".uct");
}

static void InitLights() {
    InitResType(g_unk_716e4542f8, "lighting", "msapi::res::CLightResource", ".bclgt", ".clgt");
}

void fn_71001b2e60() {
    UnkRenderResTU& tu = g_unk_716e554380;
    InitHeader(tu.header);
    fn_71001b122c();
    fn_710009ec00(&g_unk_716e453ef0, &tu.statics.factory);
    {
        CFilePathStrId paths[3] = {
            CFilePathStrId("system/fx/textures_zdr/", true),
            CFilePathStrId("system/fx/textures/", true),
            CFilePathStrId("maps/textures/", true),
        };
        fn_71001b1478(&tu.statics.paths, paths, 3, 10, nullptr, 0xf);
    }
    fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_71001b15b4), &tu.statics.paths, g_unk_7101a19000);
    new (&tu.statics.field_0x0) CFilePathStrId("textures/", true);
    fn_7100000250(CFilePathStrId_Destroy, &tu.statics.field_0x0, g_unk_7101a19000);
    new (&tu.statics.field_0x8) CFilePathStrId("system/engine/textures/debug.bctex", true);
    fn_7100000250(CFilePathStrId_Destroy, &tu.statics.field_0x8, g_unk_7101a19000);

    InitModels();
    InitFx();
    InitTextures();
    InitPrograms();
    InitMaterials();
    InitCameraAnims();
    InitFonts();
    InitGlyphs();
    InitLights();
}
