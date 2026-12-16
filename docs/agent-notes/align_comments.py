#!/usr/bin/env python3
"""Выраўноўвае хвастовыя каментарыі `// ...` па секцыях (блокі паміж пустымі радкамі).

Калонка = самы доўгі радок кода ў секцыі + 2 прабелы, акруглена ўверх да кратнага 4.
Запуск: python3 docs/agent-notes/align_comments.py src/*.h src/*.cpp src/*.tpp
"""
import sys


def split_code_comment(line):
    """Вяртае (код, каментарый) або (line, None); '//' унутры радкоў ігнаруецца."""
    in_str = False
    in_chr = False
    i = 0
    while i < len(line):
        ch = line[i]
        if in_str:
            if ch == '\\':
                i += 1
            elif ch == '"':
                in_str = False
        elif in_chr:
            if ch == '\\':
                i += 1
            elif ch == "'":
                in_chr = False
        else:
            if ch == '"':
                in_str = True
            elif ch == "'":
                in_chr = True
            elif ch == '/' and line[i:i + 2] == '//':
                code = line[:i].rstrip()
                return (code, line[i:].strip()) if code else (line, None)
        i += 1
    return line, None


def process(path):
    with open(path, encoding='utf-8', newline='') as f:
        raw = f.read()
    eol = '\r\n' if '\r\n' in raw else '\n'
    lines = raw.split(eol)
    out = []
    block = []

    def flush():
        parsed = [split_code_comment(l) for l in block]
        lens = [len(c) for c, cm in parsed if cm is not None]
        if lens:
            col = max(lens) + 2
            col = (col + 3) // 4 * 4
            for (c, cm), l in zip(parsed, block):
                out.append(c.ljust(col) + cm if cm is not None else l)
        else:
            out.extend(block)
        block.clear()

    for l in lines:
        if l.strip() == '':
            flush()
            out.append(l)
        else:
            block.append(l)
    flush()
    with open(path, 'w', encoding='utf-8', newline='') as f:
        f.write(eol.join(out))


if __name__ == '__main__':
    for p in sys.argv[1:]:
        process(p)
