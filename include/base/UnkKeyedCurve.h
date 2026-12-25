#pragma once

// Keyed float curves (unit 34 of tools/tu_map.py): sorted key times and one key per time. A curve type
// gives `count`, Times() and Keys(); its key table gives Value(i) and the tangents InTangent(i) and
// OutTangent(i). Before the first and after the last time the end value holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The first address at or after `address` that is a multiple of Alignment.
template <u64 Alignment>
static inline u64 UnkAlignUp(u64 address) {
    return (address + (Alignment - 1)) & ~(Alignment - 1);
}

// Keys of a value and one tangent.
struct UnkTangentKeys {
    struct Key {
        f32 value;
        f32 tangent;
    };
    Key keys[1];

    f32 Value(const Key& key) const { return key.value; }
    f32 InTangent(const Key& key) const { return key.tangent; }
    f32 OutTangent(const Key& key) const { return key.tangent; }
    f32 Value(s32 i) const { return keys[i].value; }
    f32 InTangent(s32 i) const { return keys[i].tangent; }
    f32 OutTangent(s32 i) const { return keys[i].tangent; }
};

// Keys whose value and tangent are packed into 16 bits each: the value covers `offset` to
// `offset + scale`, the tangent -32 to 32.
struct UnkPackedKeys {
    struct Key {
        u16 value;
        u16 tangent;
    };
    f32 scale;
    f32 offset;
    Key keys[1];

    f32 Unpack(const u16& share) const { return offset + scale * (share * (1.0f / 65535.0f)); }
    f32 Value(s32 i) const { return Unpack(keys[i].value); }
    f32 Tangent(s32 i) const { return keys[i].tangent * (64.0f / 65535.0f) - 32.0f; }
    f32 InTangent(s32 i) const { return Tangent(i); }
    f32 OutTangent(s32 i) const { return Tangent(i); }
    f32 Value(const Key& key) const { return Unpack(key.value); }
    f32 Tangent(const Key& key) const { return key.tangent * (64.0f / 65535.0f) - 32.0f; }
    f32 InTangent(const Key& key) const { return Tangent(key); }
    f32 OutTangent(const Key& key) const { return Tangent(key); }
};

// A curve of Time key times; the key table follows them, aligned to 4 bytes.
template <class Time, class KeyTable>
struct UnkKeyedCurve {
    u16 field_0x0;
    u16 count;
    u8 data[2];

    const Time* Times() const { return reinterpret_cast<const Time*>(data); }
    const KeyTable* Keys() const {
        return reinterpret_cast<const KeyTable*>(
            UnkAlignUp<4>(reinterpret_cast<u64>(Times()) + count * sizeof(Time)));
    }
};

// How a segment of a segment curve runs from its key to the next; any other value is a Hermite spline.
enum UnkSegmentMode : u8 {
    UnkSegmentMode_Linear = 0,
    UnkSegmentMode_Step = 2,
};

// A keyed curve with a mode per segment in front of the key times.
template <class Time, class KeyTable>
struct UnkSegmentCurve {
    u16 field_0x0;
    u16 count;
    u8 modes[2];

    const Time* Times() const {
        return reinterpret_cast<const Time*>(
            UnkAlignUp<sizeof(Time)>(reinterpret_cast<u64>(modes + count)));
    }
    const KeyTable* Keys() const {
        return reinterpret_cast<const KeyTable*>(
            UnkAlignUp<4>(reinterpret_cast<u64>(Times()) + count * sizeof(Time)));
    }
};

static inline f32 UnkLerp(f32 from, f32 to, f32 t) {
    return (1.0f - t) * from + t * to;
}

// The cubic Hermite spline through two values with their tangents; `t` is the elapsed share of the
// segment.
static inline f32 UnkHermite(f32 from, f32 to, f32 from_tangent, f32 to_tangent, f32 elapsed, f32 t) {
    const f32 s = t - 1.0f;
    return from + t * (t * ((from - to) * (t + t - 3.0f))) +
           elapsed * s * (s * from_tangent + t * to_tangent);
}

// Samples a curve whose segments are all Hermite splines.
template <class Curve>
static inline f32 UnkSampleHermiteCurve(const Curve* curve, f32 time) {
    const u32 count = curve->count;
    const auto* times = curve->Times();
    const auto* keys = curve->Keys();

    const s32 last = count - 1;
    if (times[static_cast<u32>(last)] <= time)
        return keys->Value(last);
    if (times[0] >= time)
        return keys->Value(0);

    // The first key after `time`.
    s32 first = 0;
    s32 next = count;
    while (first < next) {
        const s32 middle = (next + first) / 2;
        if (times[static_cast<u32>(middle)] > time)
            next = middle;
        else
            first = middle + 1;
    }

    const s32 previous = next - 1;
    const f32 start = times[static_cast<u32>(previous)];
    const f32 end = times[static_cast<u32>(next)];
    const f32 elapsed = time - start;
    const f32 t = elapsed / (end - start);
    return UnkHermite(keys->Value(previous), keys->Value(next), keys->OutTangent(previous),
                      keys->InTangent(next), elapsed, t);
}

template <class Time, class KeyTable>
static inline f32 UnkSampleCurve(const UnkKeyedCurve<Time, KeyTable>* curve, f32 time) {
    return UnkSampleHermiteCurve(curve, time);
}

// Samples a curve whose segments each have a mode.
template <class Curve>
static inline f32 UnkSampleSegmentCurve(const Curve* curve, f32 time) {
    const u32 count = curve->count;
    const auto* times = curve->Times();
    const auto* keys = curve->Keys();

    const s32 last = count - 1;
    if (times[static_cast<u32>(last)] <= time)
        return keys->Value(last);
    if (times[0] >= time)
        return keys->Value(0);

    // The first key after `time`.
    s32 first = 0;
    s32 next = count;
    while (first < next) {
        const s32 middle = (next + first) / 2;
        if (times[static_cast<u32>(middle)] > time)
            next = middle;
        else
            first = middle + 1;
    }

    const s32 previous = next - 1;
    const u8 mode = curve->modes[previous];
    if (mode == UnkSegmentMode_Step)
        return keys->Value(previous);

    const f32 start = times[static_cast<u32>(previous)];
    const f32 end = times[static_cast<u32>(next)];
    const f32 elapsed = time - start;
    const f32 t = elapsed / (end - start);
    if (mode == UnkSegmentMode_Linear)
        return UnkLerp(keys->Value(previous), keys->Value(next), t);
    const auto& from = keys->keys[previous];
    const auto& to = keys->keys[next];
    return UnkHermite(keys->Value(from), keys->Value(to), keys->OutTangent(from),
                      keys->InTangent(to), elapsed, t);
}

template <class Time, class KeyTable>
static inline f32 UnkSampleCurve(const UnkSegmentCurve<Time, KeyTable>* curve, f32 time) {
    return UnkSampleSegmentCurve(curve, time);
}
