#!/usr/bin/env python3
"""Check that trainerproc accepts native Windows and Unix preprocessor output."""

import pathlib
import subprocess
import tempfile
import unittest


ROOT = pathlib.Path(__file__).resolve().parent.parent


class TrainerLineEndingTest(unittest.TestCase):
    def test_preprocessor_output_matches_for_files_and_stdin(self):
        tool = ROOT / "tools/trainerproc/trainerproc"
        if tool.with_suffix(".exe").is_file():
            tool = tool.with_suffix(".exe")
        fixture = "src/data/debug_trainers.party"
        preprocessed = subprocess.run(
            [
                "arm-none-eabi-cpp", "-iquote", "include", "-DMODERN=1",
                "-DTESTING=0", "-DEMERALD", "-std=gnu17", "-traditional-cpp", "-",
            ],
            input=(ROOT / fixture).read_bytes(), cwd=ROOT, capture_output=True, check=True,
        ).stdout.replace(b"\r\n", b"\n")
        self.assertIn(b'# 0 "<stdin>"', preprocessed)
        (ROOT / "build").mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(prefix="trainerproc-", dir=ROOT / "build") as tmp:
            tmp = pathlib.Path(tmp)
            output = tmp / "trainers.h"
            reference = None
            for name, content in (("LF", preprocessed), ("CRLF", preprocessed.replace(b"\n", b"\r\n"))):
                for mode in ("stdin", "file"):
                    with self.subTest(line_endings=name, mode=mode):
                        input_path = tmp / "input.party"
                        input_path.write_bytes(content)
                        args = [str(tool), "-o", str(output), "-i", fixture]
                        if mode == "stdin":
                            args.append("-")
                            data = content
                        else:
                            args.append(str(input_path))
                            data = None
                        result = subprocess.run(args, input=data, cwd=ROOT, capture_output=True)
                        self.assertEqual(result.returncode, 0, result.stderr.decode(errors="replace"))
                        actual = output.read_bytes()
                        self.assertTrue(actual)
                        if reference is None:
                            reference = actual
                        self.assertEqual(actual, reference)


if __name__ == "__main__":
    unittest.main()
