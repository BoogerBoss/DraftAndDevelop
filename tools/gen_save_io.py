"""Generates mgmt/src/save_io_gen.inc: one Io<T> specialization per plain struct in mgmt's headers, listing every
data member in declaration order (M1 whole-World saves). Run from the repo root: py tools/gen_save_io.py
The output is checked in; mgmt's build reruns this when Python is found, so a new field is saved without anyone
remembering to. Members skipped: std::function, raw pointers, references, static, mutable (caches), const, and the
names in SKIP (data loaded from data/ at start, rebuilt indices, hooks)."""
import hashlib
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HDR = os.path.join(ROOT, 'mgmt', 'include', 'footballmgmt')
OUT = os.path.join(ROOT, 'mgmt', 'src', 'save_io_gen.inc')
OUT_INC = os.path.join(ROOT, 'mgmt', 'src', 'save_io_headers.inc')

# Classes with constructors / privates that the generator still walks (their persistent members only).
WALK_CLASSES = {'World'}
# Classes whose private members are saved too (they befriend saveio::Io; save_fwd.h).
PRIVATE_OK = {'League'}
# Internal views (sim_team.h's Reader clashes with reports.h's) and the profiler: nothing saved lives there.
EXCLUDE_HEADERS = {'sim_team.h', 'prof.h', 'almanac.h'}  # almanac.h: the history screen's views (nothing saved)
# World members that are static data (reloaded from data/), references, hooks or rebuilt; never saved.
SKIP = {
    'World': {'dir', 'pd', 'gen', 'L', 'rules', 'policy', 'sd', 'depthData', 'schemes', 'figures', 'market', 'draftData',
              'fog', 'dev', 'yearData', 'tiebreakers', 'negotiationData', 'reputationData', 'faData', 'tradeData',
              'positionMoves', 'valuationData', 'structureData', 'reasonData', 'practiceData', 'healthData',
              'traitData', 'facilityData', 'moodData', 'roomData', 'cultureData', 'storyData', 'ownerData', 'ladders',
              'businessData', 'tradeReview', 'tradeTraces', 'serial', 'idx_', 'dailyHooks'},
}


def strip_comments(s):
    out, i, n = [], 0, len(s)
    while i < n:
        c = s[i]
        if s.startswith('//', i):
            j = s.find('\n', i)
            i = n if j < 0 else j
        elif s.startswith('/*', i):
            j = s.find('*/', i + 2)
            i = n if j < 0 else j + 2
        elif c == '"' or c == "'":
            j = i + 1
            while j < n and s[j] != c:
                j += 2 if s[j] == '\\' else 1
            out.append(s[i:j + 1])
            i = j + 1
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def match_brace(s, i):
    """s[i] == '{'; returns the index after the matching '}'."""
    d = 0
    while i < len(s):
        if s[i] == '{':
            d += 1
        elif s[i] == '}':
            d -= 1
            if d == 0:
                return i + 1
        i += 1
    raise ValueError('unbalanced')


def split_top(s, sep):
    parts, d, cur = [], 0, []
    for c in s:
        if c in '<({[':
            d += 1
        elif c in '>)}]':
            d -= 1
        if c == sep and d == 0:
            parts.append(''.join(cur))
            cur = []
        else:
            cur.append(c)
    parts.append(''.join(cur))
    return parts


HEAD = re.compile(r'(template\s*<[^{;]*>\s*)?\b(struct|class|union|enum(?:\s+class|\s+struct)?|namespace)\s*([\w:]*)\s*(final\s*)?(:[^{;]*)?\{')


def parse_scope(body, prefix, ns, types, collect=True):
    """Walks a namespace or struct body; collects (qualified name, [fields]) into types."""
    i = 0
    stmts = []  # member statements at this level
    cur = []
    while i < len(body):
        m = HEAD.match(body, i) if (i == 0 or not (body[i - 1].isalnum() or body[i - 1] == '_')) else None
        if m and not ''.join(cur).strip().endswith(('=', 'return', '(', ',')):
            end = match_brace(body, m.end() - 1)
            kind, name = m.group(2), m.group(3)
            inner = body[m.end():end - 1]
            if kind == 'namespace':
                parse_scope(inner, prefix, (ns + '::' + name) if name else ns, types, collect)
                i = end
                continue
            if kind in ('struct', 'class') and name and not m.group(1):
                q = (prefix + '::' + name) if prefix else (ns + '::' + name)
                plain = kind == 'struct' and not m.group(5)
                fields = parse_scope(inner, q, ns, types, collect and (plain or name in WALK_CLASSES))
                if collect and fields is not None and (plain or name in WALK_CLASSES):
                    types.append((q, name, fields, plain))
            # a declaration right after the type (struct X {...} x;) is rare here; skip to ';'
            j = end
            while j < len(body) and body[j] in ' \t\r\n':
                j += 1
            i = j + 1 if j < len(body) and body[j] == ';' else j
            cur = []
            continue
        c = body[i]
        if c == '{':
            end = match_brace(body, i)
            text = ''.join(cur)
            # a function body (after ')' or 'const' / 'override' / 'noexcept') ends the statement
            if re.search(r'\)\s*(const|override|noexcept|final|\s)*$', text) or re.search(r'\boperator\b', text):
                stmts.append(text + '@FUNCTION_BODY')
                cur = []
                i = end
                # an optional ';' after a function body
                continue
            cur.append(body[i:end])
            i = end
            continue
        if c == ';':
            stmts.append(''.join(cur))
            cur = []
        else:
            cur.append(c)
        i += 1
    if prefix == '':
        return None
    fields = []
    access_private = False
    for st in stmts:
        st = st.strip()
        # access specifiers ride at the front of the next statement
        while True:
            m = re.match(r'(public|private|protected)\s*:', st)
            if not m:
                break
            access_private = m.group(1) != 'public'
            st = st[m.end():].strip()
        if not st or st.endswith('@FUNCTION_BODY'):
            continue
        if re.match(r'(using|typedef|friend|static|template|mutable|constexpr|inline|virtual|explicit|enum|operator|~)\b', st):
            continue
        # strip initializers: first top-level '=' or '{' per declarator
        decls = split_top(st, ',')
        head = decls[0]
        # function declaration: '(' before any '=' / '{' at top level
        pre = re.split(r'[={]', head, maxsplit=1)[0]
        if '(' in pre:
            continue
        m = re.match(r'(.*?)([A-Za-z_]\w*)\s*(\[[^\]]*\])?\s*$', pre.strip(), re.S)
        if not m:
            continue
        typ = m.group(1).strip()
        if typ.endswith('&'):
            fields.append(('!ref', names_hint := m.group(2)))
            continue
        if not typ or typ.endswith(('&', '*')) or 'std::function' in typ or re.match(r'const\b', typ) \
                or re.search(r'\bunique_ptr\b|\bshared_ptr\b', typ):
            continue
        if m.group(2) == 'operator':
            continue
        names = [m.group(2)]
        for d in decls[1:]:
            dpre = re.split(r'[={]', d, maxsplit=1)[0].strip()
            mm = re.match(r'([*&]*)\s*([A-Za-z_]\w*)', dpre)
            if mm and not mm.group(1):
                names.append(mm.group(2))
        fields.extend(names if not access_private else [('!private', x) for x in names])
    return fields


def main():
    types = []
    heads = []
    for f in sorted(os.listdir(HDR)):
        if not f.endswith('.h') or f in EXCLUDE_HEADERS:
            continue
        heads.append(f'#include "footballmgmt/{f}"')
        src = strip_comments(open(os.path.join(HDR, f), encoding='utf-8').read())
        src = re.sub(r'^\s*#.*$', '', src, flags=re.M)
        parse_scope(src, '', '', types)
    lines = ['// Generated by tools/gen_save_io.py from mgmt/include/footballmgmt/*.h. Do not edit.', '']
    schema = hashlib.sha1()
    seen = set()
    out_types = []
    for q, name, fields, plain in types:
        if q in seen:
            continue
        seen.add(q)
        if name not in WALK_CLASSES and any(isinstance(x, tuple) and x[0] == '!ref' for x in fields):
            continue  # a view over other state (reference members): never stored
        skip = SKIP.get(name, set())
        fs = [(x[1] if isinstance(x, tuple) else x) for x in fields
              if (not isinstance(x, tuple) or name in PRIVATE_OK) and (x[1] if isinstance(x, tuple) else x) not in skip]
        if name in WALK_CLASSES:
            fs = [x for x in fs]  # privates of walked classes are rebuilt (idx_)
        out_types.append((q, fs))
        schema.update((q + ':' + ','.join(fs) + ';').encode())
    for q, fs in out_types:
        lines.append(f'template <> struct Io<{q}> {{ template <class A> static void run(A& a, {q}& v); }};')
    lines.append('')
    for q, fs in out_types:
        body = ' '.join(f'io(a, v.{x});' for x in fs) or '(void)a; (void)v;'
        lines.append(f'template <class A> void Io<{q}>::run(A& a, {q}& v) {{ {body} }}')
    lines.append('')
    for q, fs in out_types:
        if q == '::fmgmt::World':
            body = ' '.join(f'f("{x}", v.{x});' for x in fs)
            lines.append(f'// each saved World field by name (snapshot_diff: which part of two Worlds differs)')
            lines.append(f'template <class F> void each_world_field({q}& v, F&& f) {{ {body} }}')
            stat = ['policy', 'depthData', 'schemes', 'figures', 'market', 'draftData', 'fog', 'dev', 'yearData', 'tiebreakers',
                    'negotiationData', 'reputationData', 'faData', 'tradeData', 'positionMoves', 'valuationData', 'structureData',
                    'reasonData', 'practiceData', 'healthData', 'traitData', 'facilityData', 'moodData', 'roomData', 'cultureData',
                    'storyData', 'ownerData', 'ladders', 'businessData']
            body = ' '.join(f'f("{x}", v.{x});' for x in stat)
            lines.append(f'// the static data a load reads from data/ (tests: nothing in play changes it)')
            lines.append(f'template <class F> void each_world_static({q}& v, F&& f) {{ {body} }}')
    for q, fs in out_types:
        if q in ('::fmgmt::Player', '::fmgmt::PlayerFile', '::fmgmt::TeamFile', '::fmgmt::Staff'):
            body = ' '.join(f'f("{x}", v.{x});' for x in fs)
            lines.append(f'template <class F> void each_field({q}& v, F&& f) {{ {body} }}')
    lines.append('')
    lines.append(f'inline constexpr const char* kSaveSchema = "{schema.hexdigest()}";')
    text = '\n'.join(lines) + '\n'
    hi = '// Generated by tools/gen_save_io.py: every mgmt header (the save code names their structs).\n' + '\n'.join(heads) + '\n'
    if (open(OUT_INC, encoding='utf-8').read() if os.path.exists(OUT_INC) else '') != hi:
        open(OUT_INC, 'w', encoding='utf-8', newline='\n').write(hi)
    old = open(OUT, encoding='utf-8').read() if os.path.exists(OUT) else ''
    if old != text:
        open(OUT, 'w', encoding='utf-8', newline='\n').write(text)
    else:
        os.utime(OUT)  # the build's rule is satisfied until a header changes again
    print(f'{len(out_types)} types, schema {schema.hexdigest()[:12]}' + ('' if old != text else ' (unchanged)'))


if __name__ == '__main__':
    main()
