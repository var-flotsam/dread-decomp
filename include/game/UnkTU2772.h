#pragma once

// UnkTU2772: functions of this translation unit that other files call (tools/tu_map.py unit 2772,
// 0x71012063dc-0x710123ac10). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "types.h"

struct UnkAtkChecked;
struct UnkAtkVoice_l22db9c;
struct UnkAtkEntryInfo_b0148;
struct UnkAtkRefs_b0150;
struct UnkAtkHeap_b0150;
struct UnkAtkCursor_b0150;
struct UnkAtkGroup_b0150;
struct UnkAtkTable;
struct UnkAtkBankView_b0148;
struct UnkAtkLookup_b0148;
struct UnkAtkTask;
struct UnkAtkTaskManager;
struct UnkAtkArchive;
struct UnkAtkArchive_b0148;
struct UnkAtkEmitter_b0147;
struct UnkAtkEntryIndex_b0148;
struct UnkAtkInfo_b0150;
struct UnkAtkItemRefs;
struct UnkAtkKeyedNode_b49;
struct UnkAtkListOwner;
struct UnkAtkLoader;
struct UnkAtkLoaderObject_b0148;
struct UnkAtkLock;
struct UnkAtkPlayer98;
struct UnkAtkVoice;
struct UnkAtkWave_b0150;
class UnkEffect_b0184;
struct UnkListItem;
struct UnkListOwner;
int fn_71012395a0();
u32 fn_71012069f8(UnkAtkArchive* archive, u32 id);
void* fn_7101211d30(UnkAtkLoader* self, u32 file_id, void* heap, void* arg, u32 unk);
void fn_7101206678(UnkAtkPlayer98* player, bool on, s32 frames);
bool fn_7101206ad8(UnkAtkArchive_b0148* archive, UnkAtkEntryIndex_b0148* out, s32 key);
bool fn_7101206b4c(UnkAtkArchive* archive, UnkAtkItemRefs* refs, u32 id);
bool fn_7101206e60(UnkAtkArchive* archive, u32* out, u32 id);
bool fn_7101206ed4(UnkAtkArchive* archive, u32 id, UnkAtkInfo_b0150* out);
bool fn_710120b310(UnkAtkKeyedNode_b49* node, const void* key);
void fn_710120e658(UnkEffect_b0184* effect, f32 value);
void fn_710120e660(UnkEffect_b0184* effect, f32 value, u32 index);
void fn_710121279c(UnkAtkLoaderObject_b0148* self, u32 id, void* arg);
u32 fn_7101212f5c(UnkAtkInfo_b0150* info);
void fn_7101212f94(UnkAtkWave_b0150* w, void* data, u32 mode);
void fn_7101213168(UnkAtkInfo_b0150* info);
u64 fn_71012131a0(UnkAtkWave_b0150* w, u32 index);
u64 fn_7101213294(UnkAtkWave_b0150* w, u32 index, void* data);
void fn_710122ae00(void* owner, void* object);
void fn_710122b868(void* item);
void fn_710122c43c(UnkListItem* item, u32 state);
void fn_710122c958(UnkListOwner* self, UnkListItem* item);
void fn_710122cf1c(UnkAtkListOwner* owner);
// Two passes over the emitters of a set (fn_710122f380, fn_710122f3f0).
void fn_710122d048(UnkAtkEmitter_b0147* e);
void fn_710122d3bc(UnkAtkEmitter_b0147* e);
void fn_710122faa0(UnkAtkVoice* self, void* params, u32 arg);
[[noreturn]] void fn_71012390d0(const char* a, const char* b, const char* c, u32 line, const u32* result, const char* format);
void fn_71012392d0(UnkAtkLock* lock);
void fn_71012392e0(UnkAtkLock* lock);
void fn_710120b198(void* heap, char* begin, u64 size);
void fn_710120e5d0(void* sound, f32 value, u32 x1);
void* fn_710120806c(void* player, u32 id);
void fn_7101233f2c(void* effect, u32 value);
void fn_7101234588(void* effect, u32 value);
void fn_7101234dcc(void* effect, u32 value);
u64 fn_7101214040(UnkAtkTaskManager* self);
u64 fn_7101233880(void* effect);
bool fn_7101233f24(void* effect);
u64 fn_7101234068(void* effect);
bool fn_7101234580(void* effect);
u64 fn_71012346b8(void* effect);
bool fn_7101234dc4(void* effect);
void fn_7101206630(u8* player, u32 frames);
void fn_710120d54c(void* sound, u32 frames);
void* fn_7101228d6c();
void fn_7101238f90(s64 nanoseconds);
u32 fn_710123a3f0(UnkAtkTask* task);
u64 fn_710120f124(void* param);
void fn_710120f188(void* a, void* b, void* c, void* d);
void fn_710120e5b8(void* sound, f32 value);
void fn_71012304b4(UnkAtkBankView_b0148* view, void* data);
bool fn_7101230604(UnkAtkBankView_b0148* view, UnkAtkLookup_b0148* out, u32 id, u32 flags);
void* fn_7101213640(UnkAtkTable* self);
// nn::atk (library): stops a sound and a player, with a fade, and releases them.
void fn_7101206444(u8* player, void* target);
bool fn_7101211e48(UnkAtkLoader* self, u32 id, u32 index, UnkAtkHeap_b0150* heap, void* arg);
void fn_7101215788(UnkAtkCursor_b0150* cursor, void* data);
UnkAtkGroup_b0150* fn_7101215a38(UnkAtkCursor_b0150* cursor);
bool fn_7101206ca0(UnkAtkArchive_b0148* archive, s32 key, UnkAtkEntryInfo_b0148* out);
UnkAtkRefs_b0150* fn_7101207090(UnkAtkArchive* archive, u32 id);
bool fn_710120f414(UnkAtkVoice_l22db9c* voice);
u32 fn_71012068bc(UnkAtkChecked* obj);
bool fn_7101211a64(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg);
