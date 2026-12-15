"""The tests that run a tool over the whole repository, or fuzz one, run only where DREAD_WHOLE_TREE_TESTS is set: the
hosted build workflow sets it on a push to main, the nightly run and a manual run (.github/workflows/build.yml), and
anyone may set it by hand (DREAD_WHOLE_TREE_TESTS=1). A pull request's tool tests skip them (friction audit B49,
2026-12-15): they were about half of the suite's time, and each repeats a gate that runs on main or nightly anyway.

    from tools.tests._whole_tree import whole_tree

    @whole_tree
    def test_the_table_in_this_repository_agrees_with_the_source(self): ...
"""

import os
import unittest

ENV = "DREAD_WHOLE_TREE_TESTS"

whole_tree = unittest.skipUnless(os.environ.get(ENV), f"{ENV}=1 runs the whole-repository and fuzz tests "
                                                       "(a push to main and the nightly run set it)")
