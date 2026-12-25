"""Проверки меню ЛР 2. Запуск из любой папки, Python 3.9+."""
from pathlib import Path
import subprocess
import tempfile
import re

root = Path(__file__).resolve().parent
runs = 0


def run(commands, *expected):
    global runs
    r = subprocess.run([root / 'bin' / 'Lab2.exe'], cwd=tmp,
                       input=commands.encode('utf-8'), capture_output=True,
                       check=True, timeout=12)
    out = r.stdout.decode('utf-8').replace('\r', '')
    assert not r.stderr, r.stderr
    for s in expected:
        assert s in out, (s, out[-1200:])
    for cls in ('Register', 'SIGN'):
        lines = re.findall(r'\[' + cls + r' [^]]+\] (\w+)', out)
        assert lines.count('конструктор') == lines.count('деструктор'), (cls, lines)
    runs += 1
    return out


with tempfile.TemporaryDirectory() as folder:
    tmp = Path(folder)
    pair = ('1\n1\nОрлов Пётр Рыбы 02.03.2005\n'
            '1\n2\nОрлов Иван Овен 01.04.2003\n')
    out = run(pair+'5\nОРЛОВ\n5\nКим\n0\n', 'В списке нет людей с такой фамилией.')
    assert out.index('1. Орлов Иван') < out.index('2. Орлов Пётр')
    run(pair+'3\n2\nКим Ян Рыбы 29.02.2000\n2\n4\n1\n2\n0\n',
        '1. Ким Ян', '1. Орлов Иван')
    run(pair+'1\n1\nКим Ян Овен 01.04.2003\n2\n0\n',
        '1. Ким Ян', '2. Орлов Иван')
    date_error = 'Такой даты нет. Проверьте день, месяц и год.'
    problems = [date_error]*3 + ['Проверьте название знака зодиака.', 'Введите данные по образцу']
    for message, s in zip(problems, ['Иванов Пётр Рыбы 29.02.1900', 'Иванов Пётр Овен 31.04.2001',
              'Ким Ян Рыбы 01.13.2000', 'Ким Ян Змея 01.01.2012', 'Брак']):
        run(pair+'3\n1\n'+s+'\n2\n0\n', message, '1. Орлов Иван')
    run('4\n1\n2\n0\n', 'Список пуст.', 'Введите 1.')
    for s, word, n in [('Ёлочка, ёлочка!\nЁЛОЧКА', 'Ёлочка', 3),
                       ('One two TWO', 'One', 1), ('a.bbb\nbBb!!!', 'bbb', 2),
                       ('\ufeffДОМ дом лодка. лодка!', 'лодка', 2),
                       ('123...?', '', 0), ('', '', 0)]:
        (tmp / 'слова.txt').write_text(s, encoding='utf-8')
        if n:
            run('6\nслова.txt\n0\n', 'слово: '+word, f'вхождений: {n}')
        else:
            run('6\nслова.txt\n0\n', 'нет слов')
    run('9\n5\n \n0\n', 'Введите целое число от 0 до 6.', 'Заполните это поле.')
    (tmp / 'bad').write_bytes(b'\xff\x80')
    run('6\nno.txt\n6\nbad\n0\n', 'открыть файл', 'в кодировке UTF-8')
    run('1\n1\n', 'деструктор')
    run('1\n1\nТест Ян Рыбы 01.03.2001\n'*150+'2\n0\n', '150. Тест Ян')
print(f'OK. Проверено сценариев: {runs}')
