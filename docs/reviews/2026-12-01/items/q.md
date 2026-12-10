# (q)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(q) **Partly done, from #918 and #923:** 13 functions marked minor failed with a difference in a value and
were relabelled major. #923 fixed six (0x71011cf2a4 and 0x7100e01680 now O; 0x7100d54f28, 0x7100d551c8 and
0x7100d53d24 proved minor; 0x7100ec32c0 still major, no longer failing, with 75% coverage). **Seven left**,
each with its blocker in #923's entry: 0x710007e7f8 (an out-of-line string destructor where the original
inlines it), 0x7100129ff0 and 0x710012a9a0 (the original's frame is 0x10 larger), 0x710023b580 (frame 0x10
larger, one more saved register), 0x7100b8b3bc (register allocation of a float argument), 0x7100d54020 (the
`MakeHit` statement order), 0x7100d668d4 (a stack slot shared with the hit). 18 more differ only before a
point where the original faults. Sweep A's 4 held drafts that behave are held on `decl_check` (their notes say
why). The band swept (unjudged drafts and minors) yielded 10 `behaves` of 569 and is not worth sweeping again.
