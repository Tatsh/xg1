import subprocess
import sys
import tempfile
from pathlib import Path
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))

from match import classified_sources, compare, data_bytes, data_link_script, reference_data
from reference import BASE, ROOT


class DataMatchingTest(unittest.TestCase):
  def setUp(self):
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    temporary = tempfile.TemporaryDirectory(dir=scratch)
    self.addCleanup(temporary.cleanup)
    self.directory = Path(temporary.name)
    self.assembler = ROOT / '.wiswa-ci/toolchains/gcc-2.7.2/as'
    self.linker = ROOT / '.wiswa-ci/toolchains/bin/mips-ld'
    self.assembly = (
        '.data\n.align 3\n.globl vertices\n.type vertices,@object\n'
        'vertices:\n.byte 1,2,3,4\n.size vertices,.-vertices\n'
        '.align 3\n.globl command\n.type command,@object\n'
        'command:\n.word vertices\n.size command,.-command\n')
    self.entries = {'vertices': {'address': '0x80001008', 'size': 4},
                    'command': {'address': '0x80001010', 'size': 4}}

  def assemble(self, text):
    source = self.directory / 'data.s'
    obj = self.directory / 'data.o'
    source.write_text(text)
    subprocess.run([str(self.assembler), '-mips2', str(source), '-o', str(obj)], check=True)
    return obj

  def test_relocations_and_internal_alignment_match_exact_bytes(self):
    obj = self.assemble(self.assembly)
    binary = obj.read_bytes()
    script = self.directory / 'data.ld'
    script.write_text(data_link_script(binary, self.entries))
    output = self.directory / 'data.elf'
    subprocess.run([str(self.linker), '-T', str(script), '-e', '0', str(obj), '-o', str(output)],
                   check=True)
    linked = output.read_bytes()
    self.assertEqual(data_bytes(linked, 'vertices', 4, 0x80001008), b'\x01\x02\x03\x04')
    self.assertEqual(data_bytes(linked, 'command', 4, 0x80001010), bytes.fromhex('80001008'))
    with self.assertRaisesRegex(ValueError, 'linked address differs'):
      data_bytes(linked, 'vertices', 4, 0x80001000)
    with self.assertRaisesRegex(ValueError, 'byte mismatch'):
      compare(data_bytes(linked, 'command', 4), bytes.fromhex('8000100c'), 'command')
    for size in (0, 3, 5):
      with self.assertRaisesRegex(ValueError, 'object size differs'):
        data_bytes(linked, 'vertices', size)

  def test_missing_objects_changed_sizes_and_rebased_neighbors_fail(self):
    binary = self.assemble(self.assembly).read_bytes()
    with self.assertRaisesRegex(ValueError, 'every compiled data object'):
      data_link_script(binary, {'vertices': self.entries['vertices']})
    changed = {**self.entries, 'command': {'address': '0x80001014', 'size': 4}}
    with self.assertRaisesRegex(ValueError, 'section layout'):
      data_link_script(binary, changed)
    changed['command'] = {'address': '0x80001010', 'size': 8}
    with self.assertRaisesRegex(ValueError, 'object size differs'):
      data_link_script(binary, changed)
    binary = self.assemble(self.assembly + '.local hidden\n.type hidden,@object\n'
                           'hidden:\n.word 7\n.size hidden,.-hidden\n').read_bytes()
    with self.assertRaisesRegex(ValueError, 'every compiled data object'):
      data_link_script(binary, self.entries)

  def test_separate_initialized_sections_retain_their_original_addresses(self):
    obj = self.assemble(self.assembly + '.rdata\n.align 3\n.globl constant\n'
                         '.type constant,@object\nconstant:\n.word 0x12345678\n'
                         '.size constant,.-constant\n')
    entries = {**self.entries, 'constant': {'address': '0x80004000', 'size': 4}}
    script = self.directory / 'sections.ld'
    script.write_text(data_link_script(obj.read_bytes(), entries))
    output = self.directory / 'sections.elf'
    subprocess.run([str(self.linker), '-T', str(script), '-e', '0', str(obj), '-o', str(output)],
                   check=True)
    binary = output.read_bytes()
    self.assertEqual(data_bytes(binary, 'constant', 4, 0x80004000), bytes.fromhex('12345678'))
    self.assertEqual(data_bytes(binary, 'command', 4, 0x80001010), bytes.fromhex('80001008'))

  def test_uninitialized_data_and_function_bodies_fail(self):
    binary = self.assemble(self.assembly.replace('.data', '.bss', 1)
                           .replace('.byte 1,2,3,4', '.space 4')
                           .replace('.word vertices', '.space 4')).read_bytes()
    with self.assertRaisesRegex(ValueError, 'initialised data'):
      data_link_script(binary, self.entries)
    binary = self.assemble(self.assembly + '.text\n.globl routine\n.type routine,@function\n'
                           'routine:\n jr $31\n nop\n.size routine,.-routine\n').read_bytes()
    with self.assertRaisesRegex(ValueError, 'cannot define functions'):
      data_link_script(binary, self.entries)

  def test_unresolved_pointer_relocations_fail_linking(self):
    obj = self.assemble(self.assembly.replace('.word vertices', '.word missing'))
    script = self.directory / 'missing.ld'
    script.write_text(data_link_script(obj.read_bytes(), self.entries))
    with self.assertRaises(subprocess.CalledProcessError):
      subprocess.run([str(self.linker), '-T', str(script), '-e', '0', str(obj),
                      '-o', str(self.directory / 'missing.elf')], check=True,
                     stderr=subprocess.DEVNULL)

  def test_data_sources_remain_disjoint_and_objects_cannot_overlap(self):
    exact = {'src/common/routine.c': {'routine': '0x80002000'}}
    drafts = {'src/n64/drafts/pending.c': {'function': 'pending', 'address': '0x80003000'}}
    data = {'src/n64/data.c': self.entries}
    self.assertEqual(classified_sources(exact, drafts, data),
                     set(exact) | set(drafts) | set(data))
    for source in ('src/common/routine.c', 'src/n64/drafts/pending.c'):
      with self.assertRaisesRegex(ValueError, 'separate classification'):
        classified_sources(exact, drafts, {source: self.entries})
    with self.assertRaisesRegex(ValueError, 'object identities'):
      classified_sources(exact, drafts, {'src/n64/data.c': {}})
    for entry in ({'address': '0x80001008', 'size': 0},
                  {'address': '0x80001008', 'size': -1},
                  {'address': '0x80001008', 'size': True}):
      with self.assertRaisesRegex(ValueError, 'positive size'):
        classified_sources(exact, drafts, {'src/n64/data.c': {'vertices': entry}})
    with self.assertRaisesRegex(ValueError, 'cannot overlap'):
      classified_sources(exact, drafts, {'src/n64/data.c': {
          **self.entries, 'overlap': {'address': '0x8000100a', 'size': 4}}})
    with self.assertRaisesRegex(ValueError, 'duplicate'):
      classified_sources(exact, drafts, {'src/n64/data.c': {
          'routine': {'address': '0x80001008', 'size': 4}}})
    with self.assertRaisesRegex(ValueError, 'duplicate'):
      classified_sources(exact, drafts, {**data, 'src/n64/duplicate.c': self.entries})
    with self.assertRaisesRegex(ValueError, 'duplicate'):
      classified_sources(exact, drafts, {'src/n64/data.c': {
          'vertices': {'address': '0x80003000', 'size': 4}}})

  def test_reference_data_rejects_instruction_ranges_and_image_edges(self):
    image = bytes(range(64))
    functions = [{'address': BASE + 16, 'size': 8}]
    self.assertEqual(reference_data(image, 'before', BASE + 4, 8, functions), image[4:12])
    self.assertEqual(reference_data(image, 'after', BASE + 24, 4, functions), image[24:28])
    for address, size in ((BASE - 1, 4), (BASE + 62, 4), (BASE, 0)):
      with self.assertRaisesRegex(ValueError, 'data boundary'):
        reference_data(image, 'outside', address, size, functions)
    for address, size in ((BASE + 12, 8), (BASE + 16, 4), (BASE + 20, 8)):
      with self.assertRaisesRegex(ValueError, 'overlaps an inventoried function'):
        reference_data(image, 'instructions', address, size, functions)


if __name__ == '__main__':
  unittest.main()
