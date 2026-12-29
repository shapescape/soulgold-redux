#!/usr/bin/env python3
"""Exercise the Makefile's real shard recipe without compiling a test ROM."""

import os
import pathlib
import subprocess
import tempfile
import unittest


ROOT = pathlib.Path(__file__).resolve().parent.parent


class CheckRecipeTest(unittest.TestCase):
    def run_recipe(self, *, fail_first=False, prep_fail=False, test_filter=""):
        makefile = (ROOT / "Makefile").read_text()
        section = makefile.split("check check-all: $(TEST_SHARD_ELFS)\n", 1)[1]
        recipe = section.split("\n# Other rules", 1)[0].strip().removeprefix("@")
        substitutions = {
            "$(words $^)": "3",
            "$^": "shard-0.elf shard-1.elf shard-2.elf",
            "$(PATCHELF)": "mock_patch",
            "$(ROMTESTHYDRA)": "mock_run",
            "$(ROMTEST)": "unused",
            "$(OBJCOPY)": "unused",
            "$(TESTS:%*=%)": test_filter,
            "$(TEST_SKIP_IS_FAIL)": r"\x00",
            "$(TEST_SKIP_DUPLICATE_TRAIT_TESTS)": r"\x01",
            "$$": "$",
        }
        for old, new in substitutions.items():
            recipe = recipe.replace(old, new)
        prefix = r'''
set -u
mock_patch() {
    printf '%s|' "$@" >> patch-args.txt
    printf '\n' >> patch-args.txt
    if [[ "$PREP_FAIL" == 1 ]]; then return 2; fi
    return 0
}
mock_run() {
    echo "${@: -1}" >> ran-shards.txt
    if [[ "$FAIL_FIRST" == 1 && "${@: -1}" == shard-0-headless.elf ]]; then return 1; fi
    return 0
}
'''
        (ROOT / "build").mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(prefix="check-recipe-", dir=ROOT / "build") as tmp:
            tmp = pathlib.Path(tmp)
            for shard in range(3):
                (tmp / f"shard-{shard}.elf").write_text("fixture")
            (tmp / "ran-shards.txt").touch()
            (tmp / "recipe.sh").write_text(prefix + recipe + "\n")
            env = dict(os.environ, FAIL_FIRST=str(int(fail_first)), PREP_FAIL=str(int(prep_fail)))
            result = subprocess.run(["bash", "recipe.sh"], cwd=tmp, env=env, capture_output=True, text=True)
            ran = (tmp / "ran-shards.txt").read_text().splitlines()
            patched = (tmp / "patch-args.txt").read_text().splitlines()
            return result, ran, patched

    def test_all_pass(self):
        result, ran, _ = self.run_recipe()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(len(ran), 3)

    def test_failure_still_runs_later_shards(self):
        result, ran, _ = self.run_recipe(fail_first=True)
        self.assertEqual(result.returncode, 1, result.stderr)
        self.assertEqual(ran, [f"shard-{i}-headless.elf" for i in range(3)])
        self.assertIn("FAILED shard: shard-0.elf", result.stdout)

    def test_preparation_failure_stops_before_tests(self):
        result, ran, patched = self.run_recipe(prep_fail=True)
        self.assertNotEqual(result.returncode, 0)
        self.assertEqual(ran, [])
        self.assertEqual(len(patched), 1)

    def test_filter_is_reapplied_for_each_cached_shard(self):
        for test_filter in ("Magikarp sale", ""):
            with self.subTest(test_filter=test_filter):
                result, _, patched = self.run_recipe(test_filter=test_filter)
                self.assertEqual(result.returncode, 0, result.stderr)
                self.assertEqual(len(patched), 3)
                for args in patched:
                    self.assertIn("|gTestRunnerArgv|" + test_filter + r"\0|", args)


if __name__ == "__main__":
    unittest.main()
