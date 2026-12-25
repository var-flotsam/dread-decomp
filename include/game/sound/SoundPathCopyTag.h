#pragma once

// A matching device, not a type with a meaning: the tag UnkCopyByPointer picks a second form of
// CFilePathStrId's copy, which reads the other id's pointer instead of copying its base whole. Two
// functions need it, fn_7100552af0 (src/game/UnkTU811/UnkTU811_PlaySound_l552af0.cpp) and fn_7100843a50
// (src/game/CHyperBeamGun/CHyperBeamGun_Arm_l843a50.cpp): their sound description's default path is copied
// in this form. Every other builder of the description matches with either copy. Only those two sources
// include this header; tools/fakematch.py counts building the tag as a steering
// form (kind `tag`) in the function that builds it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CFilePathStrId.h"

namespace base::global {

struct UnkCopyByPointer {};

template <>
inline CFilePathStrId::CFilePathStrId(UnkCopyByPointer, const CFilePathStrId& other) : FilePathStrIdBase{other.data} {
    if (&g_file_path_pool->empty != data)
        ++data->ref_count;
}

}  // namespace base::global
