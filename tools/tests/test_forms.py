"""tools/dread/forms.py: one definition of the offset forms for the batch screen and the form metric (no game
data)."""

import unittest

from tools.tests import _path  # noqa: F401
import fakematch
import progress
from dread import first_draft as fd
from dread import forms


class SharedDefinitionTest(unittest.TestCase):
    def test_the_screen_uses_the_shared_definitions(self):
        for name in ("BYTE_INDEX", "TYPED_OFFSET", "BYTE_ARITH", "BYTE_LOCAL", "TABLE_CALL", "TYPED_TABLE",
                     "RETYPED_CALL", "offset_forms", "byte_local_offsets"):
            self.assertIs(getattr(fd, name), getattr(forms, name), name)

    def test_every_screen_form_is_a_metric_kind_or_left_out_on_purpose(self):
        # a form added to the screen and not to the metric (or the other way) fails here (review T2)
        self.assertEqual(set(forms.offset_forms("")), set(forms.METRIC_KINDS))
        for label, kind in forms.METRIC_KINDS.items():
            if kind is not None:
                self.assertIn(kind, fakematch.KINDS, label)
                self.assertIn(kind, progress.STEERING, label)


class RulesTest(unittest.TestCase):
    def test_offset_constants(self):
        self.assertTrue(forms.is_offset_constant("0x4"))
        self.assertTrue(forms.is_offset_constant("0x0"))
        self.assertTrue(forms.is_offset_constant("8"))
        self.assertFalse(forms.is_offset_constant("1"))
        self.assertFalse(forms.is_offset_constant("0"))

    def test_cast_forms(self):
        counted = ["y = ((u32*)p)[4];", "z = reinterpret_cast<u8*>(self)[0x50c];", "w = (reinterpret_cast<u32*>(p))[2];",
                   "k = *reinterpret_cast<u32*>(self + 0x58);", "m = reinterpret_cast<char*>(self) + 0xa8ull * index;"]
        not_counted = ["x = fn(reinterpret_cast<UnkAbility*>(ability)) - 3;", "y = (u32*)p[4];",
                       "v = reinterpret_cast<void**>(g_unk_7101a20f88 + 0x10);",
                       "q = reinterpret_cast<T*>(self->items[1]);", "h = reinterpret_cast<Hdr*>(b) + 1;"]
        for s in counted:
            self.assertTrue(forms.offset_spans(s), s)
        for s in not_counted:
            self.assertFalse(forms.offset_spans(s), s)

    def test_member_offsets(self):
        self.assertEqual(len(forms.member_offset_spans("a = ((T*)&p->m)[1]; b = reinterpret_cast<T*>(&o.m) + 4;")), 2)
        self.assertEqual(forms.offset_forms("a = ((T*)&p->m)[1];")["an offset from a member's address"], 1)
        for s in ("a = ((T*)&p->m)[0];", "a = (T*)&p->m[1];", "a = f((T*)&p->m) + 1;", "a = (T*)&local + 1;",
                  "a = (T*)&p->m + 1.5f;", "a = (void*)&p->m + 1;", "a = (T*)&p->m + i;"):
            self.assertEqual(forms.member_offset_spans(s), [], s)

    def test_byte_locals_are_scoped_to_their_function(self):
        self.assertEqual(len(forms.byte_local_spans("void f(u8* self) {\n    Use(self + 0x10, self[0x20]);\n}")), 2)
        self.assertEqual(forms.byte_local_spans("void f(const char* s) {\n    Use(s[0], s + 1, s - 1.5f);\n}"), [])
        self.assertEqual(forms.byte_local_spans("void f(u8* p) {\n    char p[0x80];\n}"), [])

    def test_offset_helpers_add_a_parameter(self):
        head, body = "T& At(void* base, u64 offset) ", "{ return *(T*)((char*)base + offset); }"
        self.assertEqual(len(forms.offset_helper_spans(head, body)), 1)
        self.assertEqual(forms.offset_helper_spans("T* At(Entry* base, u32 i) ",
                                                   "{ u64 o = i * 8; return (T*)((char*)base + o); }"), [])

    def test_constant_sizes(self):
        for size in ("0x23", "13", "sizeof(self->pos)", "sizeof(T) + 1", "(u64)8"):
            self.assertTrue(forms.constant_size(size), size)
        for size in ("(u64)o.count * sizeof(u64)", "N", "m->buckets.capacity * u64(8)", "size"):
            self.assertFalse(forms.constant_size(size), size)


if __name__ == "__main__":
    unittest.main()
