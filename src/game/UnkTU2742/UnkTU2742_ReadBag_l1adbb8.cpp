// Unit 2742 (CCharClassComponent's unit): reads the values of a property bag from a file: a count, then each value's
// key, kind letter and data. `replace` writes over the values the bag has; without it those stay. False at a kind
// letter it does not know.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashStream.h"
#include "base/global/CRntFile.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/PropertyBag.h"
#include "game/UnkBlob_u71.h"
#include "game/UnkKeyedStream.h"
#include "game/UnkRecordLookup.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::CVector4D;

struct UnkGooplotRecords_ovb0123;
struct UnkSizedBytes_l1ae550;
struct UnkSizedBytes_l1ae740;
struct UnkValue16_l1afd24;
struct UnkWeightKey_b46a3;
struct UnkWeightTarget_b46a3;

// The writers that write over the key's value.
void fn_71011ae328(UnkKeyedStream* out, const void* const* key, const char* text);
void fn_71011ae550(UnkKeyedStream* out, const void* const* key, const UnkSizedBytes_l1ae550* bytes);
void fn_71011ae914(UnkKeyedStream* out, const void* const* key, s32 value);
void fn_71011aeaf8(UnkKeyedStream* out, const void* const* key, u64 value);
void fn_71011aee9c(UnkKeyedStream* out, const void* const* key, u32 value);
void fn_71011af240(UnkKeyedStream* out, const void* const* key, u64 value);
void fn_71011af5e4(UnkKeyedStream* out, const void* const* key, const void* value);
void fn_71011af984(UnkKeyedStream* out, const void* const* key, const CVector3D& value);
void fn_71011afd24(UnkKeyedStream* out, const void* const* key, const UnkValue16_l1afd24& value);
void fn_7100b18a14(UnkKeyedStream* out, const void* const* key, bool value);
void fn_71006cc484(UnkWeightTarget_b46a3* target, const UnkWeightKey_b46a3* key, f32 weight);

// The writers that leave a value the key has.
void fn_7100595e28(UnkGooplotRecords_ovb0123* self, const u64* key, f32 value);
void fn_710109703c(PropertyBag* bag, const u64& key, s32 value);
void fn_71010971fc(PropertyBag* bag, const u64& key, bool value);
void fn_71011ae740(PropertyBag* bag, const u64& key, const UnkSizedBytes_l1ae740& bytes);
void fn_71011aecdc(PropertyBag* bag, const u64& key, s64 value);
void fn_71011af080(PropertyBag* bag, const u64& key, u32 value);
void fn_71011af424(PropertyBag* bag, const u64& key, u64 value);
void fn_71011af7c4(PropertyBag* bag, const u64& key, const CVector2D& value);
void fn_71011afb64(PropertyBag* bag, const u64& key, const CVector3D& value);
void fn_71011aff04(PropertyBag* bag, const u64& key, const CVector4D& value);

void fn_71000947d4(UnkBlob_u71* self);

// Bytes that a buffer owns or that lie in a file.
struct UnkBytes_l1adbb8 {
    UnkBlob_u71 blob;

    UnkBytes_l1adbb8() { fn_71000947d4(&blob); }
    ~UnkBytes_l1adbb8() {
        if (blob.owns && blob.data) {
            delete[] static_cast<u8*>(blob.data);
            blob.data = nullptr;
        }
    }
};

// A 2D vector copied member by member.
struct UnkVector2_l1adbb8 : CVector2D {
    explicit UnkVector2_l1adbb8(const CVector2D& other) {
        x = other.x;
        y = other.y;
    }
};

struct UnkVector3_l1adbb8 : CVector3D {
    explicit UnkVector3_l1adbb8(const CVector3D& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

static inline UnkKeyedStream* Stream(PropertyBag* bag) { return reinterpret_cast<UnkKeyedStream*>(bag); }
static inline const void* const* StreamKey(const u64& key) { return reinterpret_cast<const void* const*>(&key); }

static inline void WriteTextOnce(PropertyBag* bag, const u64& key, const char* text) {
    RecordIter end{bag->records.end()};
    if (FindKeyRecord(RecordIter{bag->records.begin()}, end, key) == end) {
        u64 position = fn_710007c1a4(&bag->stream);
        CRntFile_WriteFormat(&bag->stream, "s", text);
        bag->records.PushBackCopy(PropertyRecord(position, key, 's'));
    }
}

static inline void WriteVector2(PropertyBag* bag, const u64& key, const CVector2D& value, bool replace) {
    if (replace) {
        UnkVector2_l1adbb8 copy(value);
        fn_71011af5e4(Stream(bag), StreamKey(key), &copy);
    } else {
        fn_71011af7c4(bag, key, UnkVector2_l1adbb8(value));
    }
}

static inline void WriteVector3(PropertyBag* bag, const u64& key, const CVector3D& value, bool replace) {
    if (replace)
        fn_71011af984(Stream(bag), StreamKey(key), UnkVector3_l1adbb8(value));
    else
        fn_71011afb64(bag, key, UnkVector3_l1adbb8(value));
}

static inline void WriteVector4(PropertyBag* bag, const u64& key, const CVector4D& value, bool replace) {
    if (replace) {
        base::math::UnkVector4D copy(value);
        fn_71011afd24(Stream(bag), StreamKey(key), reinterpret_cast<const UnkValue16_l1afd24&>(copy));
    } else {
        fn_71011aff04(bag, key, base::math::UnkVector4D(value));
    }
}

bool fn_71011adbb8(PropertyBag* bag, CRntFile* file, bool replace) {
    UnkKeyedStream* stream = Stream(bag);
    s32 count = 0;
    CRntFile_Read(file, &count, sizeof(count), 1);
    bag->records.Reserve(count);
    for (s32 i = 0; i < count; ++i) {
        u64 hash;
        CRntFile_Read(file, &hash, sizeof(hash), 1);
        u64 key = hash;
        u8 kind;
        CRntFile_Read(file, &kind, sizeof(kind), 1);
        switch (kind) {
        case 'p':
        case 's': {
            char text[0x200];
            fn_710007ca94(file, text);
            if (replace)
                fn_71011ae328(stream, StreamKey(key), text);
            else
                WriteTextOnce(bag, key, text);
            break;
        }
        case 'I': {
            s64 value;
            CRntFile_Read(file, &value, sizeof(value), 1);
            if (replace)
                fn_71011aeaf8(stream, StreamKey(key), value);
            else
                fn_71011aecdc(bag, key, value);
            break;
        }
        case 'U': {
            u64 value;
            CRntFile_Read(file, &value, sizeof(value), 1);
            if (replace)
                fn_71011af240(stream, StreamKey(key), value);
            else
                fn_71011af424(bag, key, value);
            break;
        }
        case 'b': {
            u8 value;
            CRntFile_Read(file, &value, sizeof(value), 1);
            if (replace)
                fn_7100b18a14(stream, StreamKey(key), value != 0);
            else
                fn_71010971fc(bag, key, value != 0);
            break;
        }
        case 'c': {
            UnkBytes_l1adbb8 bytes;
            CRntFile_Read(file, &bytes.blob.size, sizeof(bytes.blob.size), 1);
            // The bytes stay in the file's block.
            bytes.blob.data = file->data + file->position;
            CRntFile_Seek(file, bytes.blob.size, 1);
            if (replace)
                fn_71011ae550(stream, StreamKey(key), reinterpret_cast<const UnkSizedBytes_l1ae550*>(&bytes));
            else
                fn_71011ae740(bag, key, reinterpret_cast<const UnkSizedBytes_l1ae740&>(bytes));
            break;
        }
        case 'f': {
            f32 value;
            CRntFile_Read(file, &value, sizeof(value), 1);
            if (replace)
                fn_71006cc484(reinterpret_cast<UnkWeightTarget_b46a3*>(bag),
                              reinterpret_cast<const UnkWeightKey_b46a3*>(&key), value);
            else
                fn_7100595e28(reinterpret_cast<UnkGooplotRecords_ovb0123*>(bag), &key, value);
            break;
        }
        case 'i': {
            s32 value;
            CRntFile_Read(file, &value, sizeof(value), 1);
            if (replace)
                fn_71011ae914(stream, StreamKey(key), value);
            else
                fn_710109703c(bag, key, value);
            break;
        }
        case 'u': {
            u32 value;
            CRntFile_Read(file, &value, sizeof(value), 1);
            if (replace)
                fn_71011aee9c(stream, StreamKey(key), value);
            else
                fn_71011af080(bag, key, value);
            break;
        }
        case 'v': {
            CVector3D value;
            value.x = 0.0f;
            value.y = 0.0f;
            value.z = 0.0f;
            CRntFile_Read(file, &value, sizeof(value), 1);
            WriteVector3(bag, key, value, replace);
            break;
        }
        case 'w': {
            CVector4D value = {};
            CRntFile_Read(file, &value, sizeof(value), 1);
            WriteVector4(bag, key, value, replace);
            break;
        }
        case 'y': {
            CVector2D value = {};
            CRntFile_Read(file, &value, sizeof(value), 1);
            WriteVector2(bag, key, value, replace);
            break;
        }
        default:
            return false;
        }
    }
    return true;
}
