#pragma once

// CDialogComposition: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1665,
// 0x7100b0115c-0x7100b02b4c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkDlgId_ovb0069.h"
#include "types.h"

struct UnkDlgId_ovb0069;
struct UnkGuiEvent;
struct UnkMissionLogTarget_ovb0079;
void CDialogComposition_PassEventToLabelOrClosePage(UnkMissionLogTarget_ovb0079* self, UnkGuiEvent* event);
extern UnkDlgId_ovb0069 g_unk_717275db70 __attribute__((visibility("hidden")));
extern void* g_unk_7101a99f18[];
extern UnkDlgId_ovb0069 g_unk_717275db78 __attribute__((visibility("hidden")));

// A callback: an object and the function called with it (an empty one is two nulls).
struct UnkDialogCallback {
    void* object;
    void (*fn)(void*);

    UnkDialogCallback(void* o, void (*f)(void*)) : object(o), fn(f) {}
    UnkDialogCallback(const UnkDialogCallback& other) : object(other.object), fn(other.fn) {}
    UnkDialogCallback& operator=(const UnkDialogCallback& other) = default;
};

// Opens a page of the dialog `target` with a text, sending it `event`. `on_close` and `on_open` are kept with their
// ids.
struct UnkDialogText;
bool fn_7100b01e60(void* target, const UnkDialogText* text, const base::global::CStrId& event,
                   const base::global::CStrId& arg3, UnkDialogCallback on_close, const base::global::CStrId& id,
                   UnkDialogCallback on_open);
