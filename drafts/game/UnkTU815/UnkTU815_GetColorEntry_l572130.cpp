// Unit 815: returns one of three lazily built, scaled 4-float entries by index, or a default for INT_MAX.
// Names and layouts are placeholders.
#include "base/math/CVector4D.h"
#include "types.h"

using base::math::CVector4D;
using base::math::UnkVector4D;

__attribute__((visibility("hidden"))) extern UnkVector4D g_unk_7101649f44;

const UnkVector4D* fn_7100572130(s32 index) {
    static UnkVector4D s_entries[3] = {
        fn_710007b5c0(&(const CVector4D&)CVector4D{0.01f, 0.5f, 1.0f, 1.0f}, 5.0f),
        fn_710007b5c0(&(const CVector4D&)CVector4D{1.0f, 0.7f, 0.01f, 1.0f}, 5.0f),
        fn_710007b5c0(&(const CVector4D&)CVector4D{1.0f, 0.002f, 0.001f, 1.0f}, 5.0f),
    };
    if (index == 0x7fffffff) {
        return &g_unk_7101649f44;
    }
    return &s_entries[index];
}
