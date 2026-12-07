import unittest

from tools.po_add import apply

PO = 'msgid ""\nmsgstr "Language: pt_BR\\n"\n\nmsgid "CAREER MODE"\nmsgstr "MODO CARREIRA"\n'


class PoAddTest(unittest.TestCase):
    def test_adds_a_new_sentence_case_entry(self) -> None:
        text, updated, added = apply(PO, {"Career mode": "Modo carreira"})
        self.assertEqual((updated, added), (0, 1))
        self.assertTrue(text.endswith('msgid "Career mode"\nmsgstr "Modo carreira"\n'))
        self.assertIn('msgid "CAREER MODE"', text)

    def test_updates_an_existing_entry_in_place(self) -> None:
        text, updated, added = apply(PO, {"CAREER MODE": "Carreira"})
        self.assertEqual((updated, added), (1, 0))
        self.assertIn('msgid "CAREER MODE"\nmsgstr "Carreira"', text)

    def test_escapes_quotes_and_newlines(self) -> None:
        text, _, _ = apply(PO, {'Say "hi"\nnow': 'Diga "oi"\nagora'})
        self.assertIn('msgid "Say \\"hi\\"\\nnow"\nmsgstr "Diga \\"oi\\"\\nagora"', text)


if __name__ == "__main__":
    unittest.main()
