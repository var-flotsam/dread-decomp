// Static initialiser of unit 1730 (tools/tu_map.py): the header statics, the reflected action enums
// (EActionProps, EActionPlayMode, EOnActionEnd, EActionSegmentType, EActionInsertFlags) and the
// TActionInsertFlagset flag set with their conversions, then the unit's transition blend settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkTU1730.h"

using namespace unk_static_init;

extern HeaderIds g_unk_71727697a0 __attribute__((visibility("hidden")));

extern UnkEnumType g_unk_7172768f18;
void fn_7100b8caec(UnkEnumType* type, const CStrId& name, void (*factory)(void*), void* arg);
void fn_7100b8c7c0(void* e);
extern char g_unk_7172769030[];
extern TypeConverter g_unk_7172769038;
extern TypeConverter g_unk_7172769058;
void fn_7100b8e0dc(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100b8e0e8(void* dst, const void* src) __attribute__((visibility("hidden")));

extern UnkEnumType g_unk_7172769078;
void fn_7100b8cdb8(UnkEnumType* type, const CStrId& name, void (*factory)(void*), void* arg);
void fn_7100b8cc6c(void* e);
extern char g_unk_7172769190[];
extern TypeConverter g_unk_7172769198;
extern TypeConverter g_unk_71727691b8;
void fn_7100b8e0f4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100b8e100(void* dst, const void* src) __attribute__((visibility("hidden")));

extern UnkEnumType g_unk_71727691d8;
void fn_7100b8d144(UnkEnumType* type, const CStrId& name, void (*factory)(void*), void* arg);
void fn_7100b8cf38(void* e);
extern char g_unk_71727692f0[];
extern TypeConverter g_unk_71727692f8;
extern TypeConverter g_unk_7172769318;
void fn_7100b8e10c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100b8e118(void* dst, const void* src) __attribute__((visibility("hidden")));

extern UnkEnumType g_unk_7172769338;
void fn_7100b8d470(UnkEnumType* type, const CStrId& name, void (*factory)(void*), void* arg);
void fn_7100b8d2c4(void* e);
extern char g_unk_7172769450[];
extern TypeConverter g_unk_7172769458;
extern TypeConverter g_unk_7172769478;
void fn_7100b8e124(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100b8e130(void* dst, const void* src) __attribute__((visibility("hidden")));

extern UnkEnumType g_unk_7172769498;
void fn_7100b8dc1c(UnkEnumType* type, const CStrId& name, void (*factory)(void*), void* arg);
void fn_7100b8d5f0(void* e);
extern char g_unk_71727695b0[];
extern TypeConverter g_unk_71727695b8;
extern TypeConverter g_unk_71727695d8;
void fn_7100b8e13c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100b8e148(void* dst, const void* src) __attribute__((visibility("hidden")));

extern UnkEnumType g_type_TActionInsertFlagset;
void fn_7100b8dd9c(UnkEnumType* type, const CStrId& name, void* arg);
extern char g_unk_71727696e8[];
extern TypeConverter g_unk_71727696f0;
extern TypeConverter g_unk_7172769710;
void fn_7100b8e154(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100b8e160(void* dst, const void* src) __attribute__((visibility("hidden")));

// Two times: none (0 frames) and the whole animation (a fraction of 1).
extern AnimTime g_anim_time_zero;
extern AnimTime g_anim_time_whole;

static inline void SetTimeRef(AnimTimeRef& ref, AnimTimeOrigin origin, AnimTimeUnit unit) {
    ref.origin = origin;
    ref.unit = unit;
}

void InitActionEnumStatics() {
    InitHeaderIds(&g_unk_71727697a0);
    InitEnum(&g_unk_7172768f18, "EActionProps", fn_7100b8caec, fn_7100b8c7c0, g_unk_7172769030, &g_unk_7172769038,
             fn_7100b8e0dc, &g_unk_7172769058, fn_7100b8e0e8);
    InitEnum(&g_unk_7172769078, "EActionPlayMode", fn_7100b8cdb8, fn_7100b8cc6c, g_unk_7172769190, &g_unk_7172769198,
             fn_7100b8e0f4, &g_unk_71727691b8, fn_7100b8e100);
    InitEnum(&g_unk_71727691d8, "EOnActionEnd", fn_7100b8d144, fn_7100b8cf38, g_unk_71727692f0, &g_unk_71727692f8,
             fn_7100b8e10c, &g_unk_7172769318, fn_7100b8e118);
    InitEnum(&g_unk_7172769338, "EActionSegmentType", fn_7100b8d470, fn_7100b8d2c4, g_unk_7172769450,
             &g_unk_7172769458, fn_7100b8e124, &g_unk_7172769478, fn_7100b8e130);
    InitEnum(&g_unk_7172769498, "EActionInsertFlags", fn_7100b8dc1c, fn_7100b8d5f0, g_unk_71727695b0,
             &g_unk_71727695b8, fn_7100b8e13c, &g_unk_71727695d8, fn_7100b8e148);
    InitFlagSet(&g_type_TActionInsertFlagset, "TActionInsertFlagset", fn_7100b8dd9c, fn_710009a368, g_unk_71727696e8,
                TypeOf<base::reflection::ValueType<u32>>, &g_unk_71727696f0, fn_7100b8e154, &g_unk_7172769710, fn_7100b8e160);

    g_anim_time_zero = {0.0f, kAnimTimeFrames};
    g_anim_time_whole = {1.0f, kAnimTimeFraction};
    SetTimeRef(g_anim_time_ref_start, kAnimTimeAbsolute, kAnimTimeFrames);
    g_anim_time_ref_start.value = 0.0f;
    SetTimeRef(g_anim_time_ref_end, kAnimTimeAbsolute, kAnimTimeFraction);
    g_anim_time_ref_end.value = 1.0f;
    SetTimeRef(g_anim_time_ref_from_playing_frames, kAnimTimeFromPlaying, kAnimTimeFrames);
    SetTimeRef(g_anim_time_ref_from_playing_seconds, kAnimTimeFromPlaying, kAnimTimeSeconds);
    SetTimeRef(g_anim_time_ref_from_playing_fraction, kAnimTimeFromPlaying, kAnimTimeFraction);
    SetTimeRef(g_anim_time_ref_to_end_frames, kAnimTimeFromPlayingToEnd, kAnimTimeFrames);
    SetTimeRef(g_anim_time_ref_to_end_seconds, kAnimTimeFromPlayingToEnd, kAnimTimeSeconds);
    SetTimeRef(g_anim_time_ref_to_end_fraction, kAnimTimeFromPlayingToEnd, kAnimTimeFraction);
}
