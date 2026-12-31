#pragma once

// UnkTU2557: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2557,
// 0x7100e0f028-0x7100e140c0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/TypeConverter.h"
#include "base/global/CStrId.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

struct UnkSceneObj_71010e2278;
struct UnkReflType;
struct UnkLoadingScreenData;
struct UnkLoadingScreen;
void fn_7100e0f89c(UnkLoadingScreen* self);  // Constructor.
void fn_7100e0f028();
void fn_7100e1389c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100e138a8(void* dst, const void* src) __attribute__((visibility("hidden")));
extern void* g_unk_71727c0708;  // A render object the loading screen keeps (pool 0).
extern char g_unk_71727c0828;
extern UnkLoadingScreenData g_unk_71727c0870 __attribute__((visibility("hidden")));
enum class ELoadingScreen : s32;
template <> UnkReflType base::reflection::TypeObject<ELoadingScreen, UnkReflType>::object asm("g_type_ELoadingScreen");
extern base::reflection::TypeConverter g_unk_71727c0830;
extern base::reflection::TypeConverter g_unk_71727c0850;
void fn_7100e0f4d4(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
void* fn_7100e13928(void* unk, void* unk2, UnkSceneObj_71010e2278** out, const base::global::CStrId* name);
void fn_7100e10d78(UnkLoadingScreen* self, u32 kind);
struct UnkRenderPool;
struct UnkFadeTarget;
namespace base::global {
class CFilePathStrId;
}
// Loads the object at `path` into the pool, adds it to the pool's set and returns it (also through `out`).
UnkFadeTarget* fn_7100e13abc(UnkRenderPool* pool, const base::global::CFilePathStrId* path, UnkFadeTarget** out,
                             const base::global::CStrId* name);
