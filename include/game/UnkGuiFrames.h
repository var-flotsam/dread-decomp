#pragma once

// The GUI's frames, "stages" by the reflected property StageID (fn_71011d3cec): an array of 0x48-byte
// records at +0x40 of the object g_unk_717271e8f8 points to, each with its name at +0x0, its key at +0x8,
// its width and height at +0x24 and +0x2c, one over each at +0x28 and +0x30, and their ratios from +0x34
// (fn_71011f5b9c). The helpers next to the GUI manager (src/game/GUI/CGUIManager/fn_71011b7f48.cpp) find
// a frame by key (it must exist: they don't check) and scale a 2D value by it. Names and layouts are
// placeholders.
//
// Names, layouts and comments in this file: (checked #1412)

#include "types.h"

// A 2D value the scale helpers hand back in memory (copied member by member).
struct UnkLabelVec2 {
    f32 x;
    f32 y;
    UnkLabelVec2(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkLabelVec2(const UnkLabelVec2& other) : x(other.x), y(other.y) {}
};

// The value scaled by the frame `key` names: y only, by height over width (+0x38) or width over height
// (+0x34); both divided by the frame's size; both moved by half a pixel (the last two alike).
UnkLabelVec2 fn_71011b7f48(s32 key, const UnkLabelVec2& v);
UnkLabelVec2 fn_71011b7f88(s32 key, const UnkLabelVec2& v);
UnkLabelVec2 fn_71011b8078(s32 key, const UnkLabelVec2& v);
UnkLabelVec2 fn_71011b810c(s32 key, const UnkLabelVec2& v);
UnkLabelVec2 fn_71011b8160(s32 key, const UnkLabelVec2& v);

// The same over a given root (game/UnkGuiRoot.h): the frame `key` names or null (fn_71011b7a4c), and a
// size scaled by one of two root-wide scales and the frame's (fn_71011b7e7c, fn_71011b7fc8).
struct UnkGuiRoot;
struct UnkGuiFrame;
namespace base::math {
struct CVector2D;
}
UnkGuiFrame* fn_71011b7a4c(UnkGuiRoot* root, s32 key);
UnkLabelVec2 fn_71011b7e7c(UnkGuiRoot* root, s32 key, const base::math::CVector2D* v);
UnkLabelVec2 fn_71011b7fc8(UnkGuiRoot* root, s32 key, const base::math::CVector2D* v);
// The way back from fn_71011b7e7c (times the frame's size, divided by the root's scales at +0xd98), and a
// point from 0..1 to -1..1 (y times height over width), moved by half a pixel.
UnkLabelVec2 fn_71011b800c(UnkGuiRoot* root, s32 frame, const UnkLabelVec2* size);
UnkLabelVec2 fn_71011b7ec0(s32 key, const UnkLabelVec2* v);
