// Unit 151 (tools/tu_map.py): appends a uniform of up to four float vectors to the shader's list: its name,
// its values, and its location in the program's uniform tables when the program has them. Names and layouts
// are placeholders.
#include <new>

#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/UnkTU180.h"
#include "game/UnkTU230.h"
#include "types.h"

using base::global::CStrId;
using base::math::UnkVector4D;

struct UnkMixerShader;

namespace {

// One uniform the shader sets: a name, its vectors, how many are used, and where it lives in the program.
struct UnkUniformValue_l14cbb8 {
    CStrId name;              // 0x0
    UnkVector4D values[4];    // 0x8
    u32 count = 0;            // 0x48
    u64 location = 0;         // 0x50
};
static_assert(sizeof(UnkUniformValue_l14cbb8) == 0x58, "uniform layout");

// The shader's uniforms: a count, then the entries in place.
struct __attribute__((packed)) UnkUniformList_l14cbb8 {
    u32 count;
    UnkUniformValue_l14cbb8 items[1];

    void Add(const UnkUniformValue_l14cbb8& uniform) {
        new (&items[count]) UnkUniformValue_l14cbb8(uniform);
        ++count;
    }
};

struct UnkShader_l14cbb8 {
    u8 pad_0x0[0x38];
    void* program;  // 0x38
    u8 pad_0x40[0x144 - 0x40];
    UnkUniformList_l14cbb8 uniforms;  // 0x144
};
static_assert(__builtin_offsetof(UnkShader_l14cbb8, uniforms.items) == 0x148, "uniforms layout");

}  // namespace

// Sets the uniform `name` to `count` vectors of four floats.
void fn_710014cbb8(UnkMixerShader* shader, const CStrId* name, u32 count, const void* value) {
    UnkShader_l14cbb8* self = reinterpret_cast<UnkShader_l14cbb8*>(shader);
    const base::math::CVector4D* vectors = static_cast<const base::math::CVector4D*>(value);

    UnkUniformValue_l14cbb8 uniform;
    uniform.name = *name;
    uniform.count = count;
    for (u64 i = 0; i < uniform.count; ++i)
        uniform.values[i] = UnkVector4D(*vectors++);

    auto* tables = static_cast<UnkUniformTables*>(fn_71001aa028(self->program));
    if (tables)
        FindUniformLocationByName(tables, 0, &uniform.location, uniform.name.Text());
    else
        uniform.location = 0;

    self->uniforms.Add(uniform);
}
