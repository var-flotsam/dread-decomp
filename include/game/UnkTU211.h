#pragma once

// UnkTU211: functions and globals of this translation unit that other files use (tools/tu_map.py unit 211,
// 0x7100190154-0x7100194a9c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "types.h"

struct UnkKeyPlayer_b0197;
struct UnkKeyRequest_b0197;
struct UnkEntryListA1_134;
struct UnkDecalResourceMgr;
extern UnkDecalResourceMgr* g_unk_716e352450;
bool fn_7100193410(UnkEntryListA1_134* list, u32 index, u32 slot, const base::math::UnkVector4D& value, u32 flag);
namespace base { namespace color { struct CColor4F; } }
// Reads colour `colorIndex` of entry `entryIndex` (selector 0 or 1) into `out`; false for another selector.
bool fn_71001934e0(UnkEntryListA1_134* list, u32 entryIndex, u32 colorIndex, base::color::CColor4F* out,
                   u32 selector);
void fn_7100192f08(void* obj, bool flag);
void fn_71001933cc(void*);
u64 fn_710019199c(UnkKeyPlayer_b0197* self, const UnkKeyRequest_b0197* request, void* track);
u64 fn_7100191d40(UnkKeyPlayer_b0197* self, const UnkKeyRequest_b0197* request, void* track);
extern char g_unk_7101a1dca0[];
extern char g_unk_7101a1dcc8[];
extern char g_unk_7101a1dcf0[];
extern void* g_unk_7101a1dc70[];
void fn_7100192df4(void* member);
void fn_7100192f6c(char* model, f32 step, bool flag);
u64 fn_710019190c(char* p0, char* p1);
