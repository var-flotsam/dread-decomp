// Unit 151 (tools/tu_map.py): appends a uniform of up to four float vectors to the shader's list: its name,
// its values, and its location in the program's uniform tables when the program has them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
    CStrId name;            // 0x0
    UnkVector4D values[4];  // 0x8
    u32 count = 0;          // 0x48
    u64 location = 0;       // 0x50
};
static_assert(sizeof(UnkUniformValue_l14cbb8) == 0x58, "uniform layout");

struct UnkShader_l14cbb8 {
    u8 pad_0x0[0x38];
    void* program;  // 0x38
    u8 pad_0x40[0x144 - 0x40];
    u32 uniform_count;  // 0x144
    alignas(8) u8 uniforms[1];  // 0x148

    UnkUniformValue_l14cbb8* Uniforms() { return reinterpret_cast<UnkUniformValue_l14cbb8*>(uniforms); }
};
static_assert(__builtin_offsetof(UnkShader_l14cbb8, uniforms) == 0x148, "uniforms layout");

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

    new (&self->Uniforms()[self->uniform_count]) UnkUniformValue_l14cbb8(uniform);
    ++self->uniform_count;
}
