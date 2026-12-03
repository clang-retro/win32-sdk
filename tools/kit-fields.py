#!/usr/bin/env python3
"""Compare the members of the structures and enumerations of our headers
with the members of a kit's headers.

The script reads your own copy of a Microsoft kit. For each typedef of a
struct, union or enum, it writes the names of the members in their order,
and the explicit value of each enumerator. It also writes the name and
the value of each constant (#define NAME value). It keeps no other text
of the kit. Then it compares our headers with these names. A difference
in the order of the members, in an enumerator value or in a constant is
an ABI error.

  python3 tools/kit-fields.py scan "KIT/inc;KIT/inc/ddk" kbd.h,sddef.h -o f.json
  python3 tools/kit-fields.py compare f.json include/kbd.h kernel/include/sddef.h
"""
import argparse
import json
import os
import re
import sys

TYPEDEF = re.compile(r'typedef\s+(struct|union|enum)\s*(?:[A-Za-z_]\w*)?\s*\{', re.S)


def strip(text):
    """Remove comments and preprocessor lines from C text."""
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    text = re.sub(r'//[^\n]*', ' ', text)
    return re.sub(r'^\s*#.*?(?<!\\)$', ' ', text, flags=re.M)


def body_end(text, i):
    """Return the index after the brace that closes the brace at i."""
    depth = 0
    for j in range(i, len(text)):
        if text[j] == '{':
            depth += 1
        elif text[j] == '}':
            depth -= 1
            if depth == 0:
                return j + 1
    return len(text)


# A function pointer member: "RET (CALLCONV *NAME)(ARGS)".
FUNC_PTR = re.compile(r'\(\s*(?:\w+\s+)*\*\s*(\w+)\s*\)\s*\(')


def members(kind, body):
    """Return the member names of a struct/union/enum body (top level)."""
    out, depth, cur = [], 0, ''
    for ch in body:
        if ch == '{':
            depth += 1
        elif ch == '}':
            depth -= 1
        if depth == 0 and ch in (';' if kind != 'enum' else ','):
            out.append(cur); cur = ''
        else:
            cur += ch if depth == 0 or ch not in '{}' else ''
    out.append(cur)
    names = []
    for m in out:
        m = re.sub(r'\[[^\]]*\]', '', m)
        if kind == 'enum':
            parts = m.split('=', 1)
            ids = re.findall(r'[A-Za-z_]\w*', parts[0])
            if ids:
                val = ' '.join(parts[1].split()) if len(parts) > 1 else ''
                names.append(ids[0] + ('=' + val if val else ''))
            continue
        fp = FUNC_PTR.search(m)
        if fp:
            names.append(fp.group(1))
            continue
        ids = re.findall(r'[A-Za-z_]\w*', m.split(':')[0])
        if ids:
            names.append(ids[-1])
    return names


DEFINE = re.compile(r'^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)[ \t]+'
                    r'((?:[^\n\\]|\\\n)+)$', re.M)


def defines(text):
    """Return {name: value} for the object-like #defines of a header, with
    comments removed and white space made single."""
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    text = re.sub(r'//[^\n]*', ' ', text)
    return {m.group(1): ' '.join(m.group(2).replace('\\\n', ' ').split())
            for m in DEFINE.finditer(text)}


def scan(text):
    """Return {typedef name: [kind, members]} for one header, and the
    constants under the key '#define'."""
    res = {'#define': ['define', defines(text)]}
    text = strip(text)
    for m in TYPEDEF.finditer(text):
        start = m.end() - 1
        end = body_end(text, start)
        tail = re.match(r'\s*([^;]*);', text[end:])
        names = re.findall(r'[A-Za-z_]\w*', tail.group(1)) if tail else []
        names = [n for n in names if n not in ('FAR', 'NEAR', 'far', 'near', 'const')]
        if names:
            res[names[0]] = [m.group(1), members(m.group(1), text[start + 1:end - 1])]
    return res




def cmd_scan(a):
    """Write the members of the typedefs of the named kit headers as JSON."""
    heads = [h.lower() for h in a.headers.split(',')]
    res = {}
    for root in a.roots.split(';'):
        for dp, _, files in os.walk(root):
            for f in files:
                if f.lower() in heads and f.lower() not in res:
                    text = open(os.path.join(dp, f), encoding='latin1').read()
                    res[f.lower()] = scan(text)
    json.dump(res, open(a.output, 'w'), indent=0)
    print('%s: %d headers, %d typedefs' % (a.output, len(res),
                                          sum(len(v) for v in res.values())))


def same_value(ours, kit):
    """Return False when two #define values differ. Ignore white space
    and the case of number literals (0X10L is 0x10l)."""
    def lit(m):
        t = m.group(0).lower().rstrip('ul')
        try:
            return str(int(t, 0) if not re.fullmatch(r'0\d+', t) else
                       int(t, 8))
        except ValueError:
            return m.group(0).lower()

    def norm(v):
        return re.sub(r'\b\d\w*', lit, v.replace(' ', ''))
    def ev(v):
        if re.fullmatch(r'[0-9()<>|+*~ -]+', v):
            try:
                return eval(v)
            except Exception:
                pass
        return v
    return ev(norm(ours)) == ev(norm(kit))


def cmd_compare(a):
    """Print each typedef of the kit that our header lacks or differs from.
    Return 1 when there is a difference."""
    kit = json.load(open(a.reference))
    bad = 0
    for path in a.headers:
        name = os.path.basename(path).lower()
        ours = scan(open(path, encoding='latin1').read())
        kd = kit.get(name, {}).get('#define', ['define', {}])[1]
        od = ours['#define'][1]
        for d in sorted(kd):
            if d in od and same_value(od[d], kd[d]) is False:
                print('%s: #define %s differs\n  kit:  %s\n  ours: %s'
                      % (name, d, kd[d], od[d]))
                bad += 1
        lack = sorted(d for d in kd if d not in od)
        if lack and a.defines:
            print('%s: %d constants are not defined: %s'
                  % (name, len(lack), ' '.join(lack)))
        for td, (kind, mem) in sorted(kit.get(name, {}).items()):
            if td == '#define':
                continue
            if td not in ours:
                print('%s: %s %s is missing' % (name, kind, td))
                bad += 1
            elif ours[td][1] != mem:
                print('%s: %s differs\n  kit:  %s\n  ours: %s'
                      % (name, td, ' '.join(mem), ' '.join(ours[td][1])))
                bad += 1
    return 1 if bad else 0


def main():
    """Parse the command line and run the scan or compare command."""
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[1])
    sub = ap.add_subparsers(dest='cmd', required=True)
    s = sub.add_parser('scan', help="read the typedefs of a kit's headers")
    s.add_argument('roots', help="the kit's include folders, separated by ;")
    s.add_argument('headers', help='the header names, separated by ,')
    s.add_argument('-o', '--output', required=True)
    c = sub.add_parser('compare', help='compare our headers with the scan')
    c.add_argument('reference', help='the JSON file that scan wrote')
    c.add_argument('headers', nargs='+')
    c.add_argument('--defines', action='store_true',
                   help='also list the constants that our headers lack')
    a = ap.parse_args()
    return cmd_scan(a) if a.cmd == 'scan' else cmd_compare(a)


if __name__ == '__main__':
    sys.exit(main())
