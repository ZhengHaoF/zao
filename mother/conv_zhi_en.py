# -*- coding: utf-8 -*-
"""把 zhi 中文关键字源码转成英文关键字版本。
只替换代码区的整字关键词，注释/字符串/字符字面量原样保留。
"""
import sys, collections

MAP = {
    '跳出': 'break', '分支': 'case', '字符': 'char',
    '无整8': 'uint8_t', '无整16': 'uint16_t', '无整32': 'uint32_t', '无整64': 'uint64_t',
    '默认': 'default', '否则': 'else', '枚举': 'enum', '如果': 'if',
    '整数': 'int', '返回': 'return', '取大小': 'sizeof', '结构': 'struct',
    '选择': 'switch', '跳转': 'goto', '当': 'while', '无': 'void',
    '开始': 'main',
}

def is_ident_char(c):
    return c.isalnum() or c == '_' or ord(c) > 127

def convert(src):
    out = []
    i, n = 0, len(src)
    stats = collections.Counter()
    while i < n:
        c = src[i]
        # 行注释
        if c == '/' and i + 1 < n and src[i+1] == '/':
            j = src.find('\n', i)
            if j < -1: j = n - 1
            out.append(src[i:j+1] if j <= n-1 else src[i:])
            i = (j + 1) if j < n else n
            continue
        # 块注释
        if c == '/' and i + 1 < n and src[i+1] == '*':
            j = src.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append(src[i:j])
            i = j
            continue
        # 字符串 / 字符字面量
        if c in ('"', "'"):
            q = c
            j = i + 1
            while j < n:
                if src[j] == '\\':
                    j += 2
                    continue
                if src[j] == q:
                    j += 1
                    break
                if src[j] == '\n':
                    break
                j += 1
            out.append(src[i:j])
            i = j
            continue
        # 标识符 / 关键词
        if is_ident_char(c):
            j = i
            while j < n and is_ident_char(src[j]):
                j += 1
            tok = src[i:j]
            if tok in MAP:
                out.append(MAP[tok])
                stats[tok] += 1
            else:
                out.append(tok)
            i = j
            continue
        out.append(c)
        i += 1
    return ''.join(out), stats

def main():
    src_path, dst_path = sys.argv[1], sys.argv[2]
    with open(src_path, 'rb') as f:
        raw = f.read()
    text = raw.decode('gbk')
    new_text, stats = convert(text)
    with open(dst_path, 'wb') as f:
        f.write(new_text.encode('gbk'))
    total = sum(stats.values())
    print(f'替换总数: {total}')
    for k, v in stats.most_common():
        print(f'  {k} -> {MAP[k]:<7} {v}')

if __name__ == '__main__':
    main()
