import importlib.util
import io
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
SPEC = importlib.util.spec_from_file_location('draft_score', ROOT / 'tools/draft-score.py')
score = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(score)


class DraftBoundaryTest(unittest.TestCase):
  def test_only_sized_function_and_alignment_padding_are_accepted(self):
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=scratch) as directory:
      source = Path(directory) / 'boundary.s'
      output = Path(directory) / 'boundary.o'

      def assemble(tail='', size='.-routine'):
        source.write_text(
            '.text\n.balign 16\n.set noreorder\n.globl routine\n.type routine,@function\n'
            'routine:\n jr $31\n nop\n.size routine,' + size + '\n' + tail)
        subprocess.run([str(ROOT / '.wiswa-ci/toolchains/gcc-2.7.2/as'), '-mips2',
                        str(source), '-o', str(output)], check=True)
        return ELFFile(io.BytesIO(output.read_bytes()))

      expected = bytes.fromhex('03e0000800000000')
      self.assertEqual(score.draft_body(assemble(), 'routine', 0), expected)
      with self.assertRaisesRegex(ValueError, 'outside its function boundary'):
        score.draft_body(assemble('.word 1\n'), 'routine', 0)
      with self.assertRaisesRegex(ValueError, 'outside its function boundary'):
        score.draft_body(assemble('.space 32\n'), 'routine', 0)
      with self.assertRaisesRegex(ValueError, 'Invalid draft function boundary'):
        score.draft_body(assemble(size='64'), 'routine', 0)
      with self.assertRaisesRegex(ValueError, 'Invalid draft function boundary'):
        score.draft_body(assemble(size='0'), 'routine', 0)
      with self.assertRaisesRegex(ValueError, 'one complete function'):
        score.draft_body(assemble(), 'different', 0)
      with self.assertRaisesRegex(ValueError, 'one complete function'):
        score.draft_body(assemble(), 'routine', 4)
      with self.assertRaisesRegex(ValueError, 'one complete function'):
        score.draft_body(assemble('.type other,@function\nother:\n jr $31\n nop\n'
                                 '.size other,.-other\n'), 'routine', 0)


if __name__ == '__main__':
  unittest.main()
