// CGunComponent unit (tools/tu_map.py unit 1304): the reflected function AddPrimaryGun, called with its
// arguments in a file. Reads the gun's names, value and numbers, creates the gun, and gives it the model
// colour when the entry goes on with one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/color/CColor4F.h"
#include "base/global/CRntFile.h"
#include "game/UnkTU56.h"
#include "reflected/CGun.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CRntFile;

struct UnkGunComponent_l83b0c4;
struct UnkPrimaryGun_l83b0c4;
UnkPrimaryGun_l83b0c4* fn_710083b0c4(UnkGunComponent_l83b0c4* self, const char* name, const char* type_name,
                                     const char* c, f32 value, const char* handle_name, const char* e,
                                     const char* f, const char* g, const char* h, UnkNoArg unused, s32 i, s32 j);

// A colour with no alpha, as the file holds it.
struct UnkColor3_l83fcf4 {
    f32 r, g, b;
};

static inline f32 NotNegative_l83fcf4(f32 x) {
    return x <= 0.0f ? 0.0f : x;
}

bool fn_710083fcf4(char* self, const void* stream) {
    CRntFile* file = reinterpret_cast<CRntFile*>(const_cast<void*>(stream));
    char name[0x80] = {};
    char type_name[0x80] = {};
    char c[0x80] = {};
    f32 value = 0.0f;
    char handle_name[0x80] = {};
    char e[0x80] = {};
    char f[0x80] = {};
    char g[0x80] = {};
    char h[0x80] = {};
    char unused[0x80] = {};
    s32 i = -1;
    s32 j = -1;
    UnkColor3_l83fcf4 color = {0.0f, 0.0f, 0.0f};
    fn_710007ca94(file, name);
    fn_710007ca94(file, type_name);
    fn_710007ca94(file, c);
    CRntFile_Read(file, &value, 4, 1);
    fn_710007ca94(file, handle_name);
    fn_710007ca94(file, e);
    fn_710007ca94(file, f);
    fn_710007ca94(file, g);
    fn_710007ca94(file, h);
    fn_710007ca94(file, unused);  // the creation below takes it but reads nothing of it
    CRntFile_Read(file, &i, 4, 1);
    CRntFile_Read(file, &j, 4, 1);
    bool at_end = true;
    if (file->position < file->size) {
        CRntFile_Read(file, &color, sizeof(color), 1);
        at_end = false;
    }
    CGun* gun = reinterpret_cast<CGun*>(fn_710083b0c4(reinterpret_cast<UnkGunComponent_l83b0c4*>(self), name, type_name,
                                                      c, value, handle_name, e, f, g, h, UnkNoArg(), i, j));
    if (at_end)
        return true;
    if (gun) {
        CColor4F opaque;  // the colour in full: no component below 0, alpha 1
        opaque.r = NotNegative_l83fcf4(color.r);
        opaque.g = NotNegative_l83fcf4(color.g);
        opaque.b = NotNegative_l83fcf4(color.b);
        opaque.a = 1.0f;
        gun->model_color = opaque;
        gun->has_model_color = true;
    }
    return true;
}
