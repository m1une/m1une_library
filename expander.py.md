---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: py
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://github.com/m1une/m1une_library/blob/main
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/python.py\"\
    , line 96, in bundle\n    raise NotImplementedError\nNotImplementedError\n"
  code: "import argparse\nimport io\nimport os\nimport re\nimport sys\nfrom contextlib\
    \ import redirect_stdout\nfrom dataclasses import dataclass\n\nLIBRARY_ROOT =\
    \ os.path.abspath(os.path.dirname(__file__))\nLIBRARY_PARENT = os.path.dirname(LIBRARY_ROOT)\n\
    INCLUDE_PATHS = ('.', LIBRARY_ROOT, LIBRARY_PARENT)\nGITHUB_SOURCE_ROOT = 'https://github.com/m1une/m1une_library/blob/main'\n\
    visited = set()\nconditional_guards = {}\nskipped_defined_macros = {'LOCAL'}\n\
    \n\ndef line_marker_name(display_name):\n    \"\"\"\n    Builds a diagnostic filename\
    \ that is safe for syntax highlighters.\n\n    Ace misparses a #line filename\
    \ containing a path separator and can treat the\n    following source line as\
    \ part of a string. The filename is only used for\n    diagnostics, so keep its\
    \ path context with a separator that cannot trigger\n    that tokenizer bug.\n\
    \    \"\"\"\n    return re.sub(r'[/\\\\]+', '::', display_name).replace('\"',\
    \ \"'\")\n\n\ndef resolve_include(header, current_file_dir):\n    \"\"\"\n   \
    \ Finds the absolute path for a given header file.\n    It first checks relative\
    \ to the current file's directory,\n    then checks the global include paths.\n\
    \    \"\"\"\n    relative_path = os.path.join(current_file_dir, header)\n    if\
    \ os.path.isfile(relative_path):\n        return os.path.abspath(relative_path)\n\
    \n    for path in INCLUDE_PATHS:\n        full_path = os.path.join(path, header)\n\
    \        if os.path.isfile(full_path):\n            return os.path.abspath(full_path)\n\
    \    return None\n\n\ndef library_source_url(path):\n    \"\"\"Returns the GitHub\
    \ URL for a file inside this library repository.\"\"\"\n    relative_path = os.path.relpath(os.path.abspath(path),\
    \ LIBRARY_ROOT)\n    if relative_path == os.pardir or relative_path.startswith(os.pardir\
    \ + os.sep):\n        return None\n    return f'{GITHUB_SOURCE_ROOT}/{relative_path.replace(os.sep,\
    \ \"/\")}'\n\n\ndef macro_name(value):\n    if not re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',\
    \ value):\n        raise argparse.ArgumentTypeError('expected a C++ macro name')\n\
    \    return value\n\n\ndef branch_condition(directive, expression):\n    \"\"\"\
    Return True/False for known branches, or None to defer to the compiler.\"\"\"\n\
    \    if directive == 'else':\n        return True\n    expression = expression.replace('\\\
    \\\\n', '')\n    expression = re.sub(r'/\\*.*?\\*/|//.*', ' ', expression, flags=re.DOTALL).strip()\n\
    \    if directive.endswith('def'):\n        if expression in skipped_defined_macros:\n\
    \            return directive.endswith('ndef')\n        return None\n\n    # Match\
    \ the whole expression. In particular, defined(LOCAL) || FEATURE\n    # must still\
    \ depend on FEATURE in the submission.\n    match = re.fullmatch(\n        r'(!?)\\\
    s*(?:defined\\s*\\(\\s*(\\w+)\\s*\\)|defined\\s+(\\w+)|(\\w+))',\n        expression,\n\
    \    )\n    if match and any(name in skipped_defined_macros for name in match.groups()[1:]):\n\
    \        return bool(match[1])\n    return None\n\n\n@dataclass\nclass Conditional:\n\
    \    parent_seen: set\n    done: bool = False       # A branch is guaranteed to\
    \ match, or the parent is skipped.\n    skip: bool = False       # Discard the\
    \ current branch.\n    emitted: bool = False    # An unresolved condition needs\
    \ a matching #endif.\n\n\n# Only a newline outside these tokens can begin a new\
    \ directive. Keep the\n# original spelling (including raw-string payloads) for\
    \ the compiler.\nLOGICAL_LINE_TOKEN = re.compile(\n    r'//(?:\\\\\\n|[^\\n])*|/\\\
    *[\\s\\S]*?\\*/'\n    r'|(?:u8|[LuU])?R\"(?P<delimiter>[^\\s()\\\\]{0,16})\\([\\\
    s\\S]*?\\)(?P=delimiter)\"'\n    r'|\"(?:\\\\[\\s\\S]|[^\"\\\\\\n])*\"'\n    r\"\
    |(?<!\\w)(?:u8|[LuU])?'(?:\\\\[\\s\\S]|[^'\\\\\\n])*'\"\n    r'|\\\\\\n|\\n'\n\
    )\n\n\n# A block comment can appear anywhere whitespace is allowed around a\n\
    # directive. Stop at the first closing delimiter, even on a multi-line input.\n\
    PP_SPACE = r'(?:\\s|/\\*(?:[^*]|\\*(?!/))*\\*/|\\\\\\n)*'\nCONDITIONAL_DIRECTIVE\
    \ = re.compile(rf'{PP_SPACE}#{PP_SPACE}(if|ifdef|ifndef|elif|elifdef|elifndef|else|endif)\\\
    b')\nLOCAL_INCLUDE = re.compile(rf'{PP_SPACE}#{PP_SPACE}include{PP_SPACE}\"([^\"\
    ]+)\"')\n\n\ndef logical_lines(source):\n    \"\"\"Group physical lines without\
    \ losing original line numbers for #line.\"\"\"\n    lines = []\n    start = 0\n\
    \    for token in LOGICAL_LINE_TOKEN.finditer(source):\n        if token[0] !=\
    \ '\\n':\n            continue\n        line = source[start:token.end()]\n   \
    \     lines.append(line)\n        lines.extend([''] * (line.count('\\n') - 1))\n\
    \        start = token.end()\n    if start < len(source):\n        lines.append(source[start:]\
    \ + '\\n')\n    return lines\n\n\ndef include_guard_lines(lines):\n    \"\"\"\
    Strip an include guard only if it encloses the entire file.\"\"\"\n    for i,\
    \ line in enumerate(lines):\n        if line.strip() == '#pragma once':\n    \
    \        return {i}\n\n    nonempty = (i for i, line in enumerate(lines) if line.strip())\n\
    \    first, second = next(nonempty, None), next(nonempty, None)\n    if second\
    \ is None:\n        return set()\n    guard = re.match(r'\\s*#\\s*ifndef\\s+(\\\
    w+)\\b', lines[first])\n    define = re.match(r'\\s*#\\s*define\\s+(\\w+)\\b',\
    \ lines[second])\n    if not guard or not define or guard[1] != define[1]:\n \
    \       return set()\n\n    depth = 1\n    for i in nonempty:\n        match =\
    \ CONDITIONAL_DIRECTIVE.match(lines[i])\n        if not match:\n            continue\n\
    \        if match[1].startswith('if'):\n            depth += 1\n        elif match[1]\
    \ == 'endif':\n            depth -= 1\n            if depth == 0:\n          \
    \      if next(nonempty, None) is None:\n                    return {first, second,\
    \ i}\n                return set()\n        elif depth == 1:\n            return\
    \ set()  # An outer #else or #elif is not an include guard.\n    return set()\n\
    \n\ndef submission_lines(numbered_lines, seen):\n    \"\"\"Remove local branches\
    \ while preserving unresolved conditional chains.\"\"\"\n    stack = []\n    for\
    \ i, line in numbered_lines:\n        match = CONDITIONAL_DIRECTIVE.match(line)\n\
    \        if not match:\n            if not stack or not stack[-1].skip:\n    \
    \            yield i, line, seen\n            continue\n\n        directive =\
    \ match[1]\n        if directive.startswith('if'):\n            stack.append(Conditional(seen,\
    \ done=bool(stack and stack[-1].skip)))\n        elif not stack:\n           \
    \ yield i, line, seen  # Let the compiler diagnose unmatched directives.\n   \
    \         continue\n\n        frame = stack[-1]\n        if directive == 'endif':\n\
    \            stack.pop()\n            seen = frame.parent_seen\n            if\
    \ frame.emitted:\n                yield i, line, seen\n            continue\n\n\
    \        condition = branch_condition(directive, line[match.end():])\n       \
    \ frame.skip = frame.done or condition is False\n        if frame.skip:\n    \
    \        continue\n        frame.done = condition is True\n        if frame.done:\n\
    \            if not frame.emitted:\n                continue\n            if directive\
    \ != 'else':\n                line = '#else\\n'\n        else:\n            if\
    \ not frame.emitted and directive.startswith('elif'):\n                line =\
    \ '#' + directive[2:] + line[match.end():]\n            frame.emitted = True\n\
    \n        # An include in one possible branch is not guaranteed in another.\n\
    \        seen = frame.parent_seen.copy()\n        yield i, line, seen\n\n\ndef\
    \ expand_file(path, display_name=None, mention_source=False, seen=None):\n   \
    \ \"\"\"Recursively inline local includes and remove redundant guards.\"\"\"\n\
    \    if seen is None:\n        seen = visited\n    abs_path = os.path.abspath(path)\n\
    \    if abs_path in seen:\n        return\n    seen.add(abs_path)\n\n    # A conditionally\
    \ included file may also be needed later. Let the\n    # compiler deduplicate\
    \ those copies, including headers using pragma once.\n    if seen is not visited\
    \ and abs_path not in conditional_guards:\n        conditional_guards[abs_path]\
    \ = f'M1UNE_EXPANDED_HEADER_{len(conditional_guards)}'\n    guard = conditional_guards.get(abs_path)\n\
    \    if guard:\n        print(f'#ifndef {guard}')\n        print(f'#define {guard}')\n\
    \n    if display_name is None:\n        display_name = os.path.relpath(path, LIBRARY_ROOT)\n\
    \    marker_name = line_marker_name(display_name)\n\n    print(f'// BEGIN: {display_name}')\n\
    \    if mention_source:\n        source_url = library_source_url(abs_path)\n \
    \       if source_url:\n            print(f'// Source: {source_url}')\n\n    with\
    \ open(path, encoding='utf-8') as f:\n        lines = logical_lines(f.read())\n\
    \n    lines_to_skip = include_guard_lines(lines)\n    first_line_emitted = False\n\
    \    current_file_dir = os.path.dirname(path)\n    source = ((i, line) for i,\
    \ line in enumerate(lines) if line and i not in lines_to_skip)\n    for i, line,\
    \ branch_seen in submission_lines(source, seen):\n        if not first_line_emitted:\n\
    \            print(f'#line {i + 1} \"{marker_name}\"')\n            first_line_emitted\
    \ = True\n\n        m = LOCAL_INCLUDE.match(line)\n        if m:\n           \
    \ header = m.group(1)\n            resolved = resolve_include(header, current_file_dir)\n\
    \            if resolved:\n                expand_file(resolved, header, mention_source=True,\
    \ seen=branch_seen)\n                next_line = i + 1 + line.count(\"\\n\")\n\
    \                print(f'#line {next_line} \"{marker_name}\"')\n            else:\n\
    \                print(f'{path}:{i + 1}: warning: include not found: \"{header}\"\
    ',\n                      file=sys.stderr)\n                print(line, end='')\n\
    \        else:\n            print(line, end='')\n\n    print(f'// END: {display_name}')\n\
    \    if guard:\n        print(f'#endif  // {guard}')\n\n\nif __name__ == '__main__':\n\
    \    parser = argparse.ArgumentParser(\n        description='Inline local C++\
    \ headers into a submission source.'\n    )\n    parser.add_argument(\n      \
    \  '--local-macro', type=macro_name, default='LOCAL', metavar='NAME',\n      \
    \  help='treat NAME as undefined for submission (default: LOCAL)',\n    )\n  \
    \  parser.add_argument(\n        '--compress',\n        action='store_true',\n\
    \        help='compress the expanded source using compressor.py',\n    )\n   \
    \ parser.add_argument(\n        '--no-x86-simd',\n        action='store_true',\n\
    \        help='omit code guarded by M1UNE_FPS_HAS_X86_SIMD',\n    )\n    parser.add_argument(\n\
    \        '--no-rename', action='store_true',\n        help='keep identifiers unchanged\
    \ when using --compress',\n    )\n    parser.add_argument('main_file', help='the\
    \ C++ source file to expand')\n    arguments = parser.parse_args()\n    if arguments.no_rename\
    \ and not arguments.compress:\n        parser.error('--no-rename requires --compress')\n\
    \n    skipped_defined_macros = {arguments.local_macro}\n    with io.StringIO()\
    \ as buffer, redirect_stdout(buffer):\n        # Leave compound expressions to\
    \ the preprocessor with the same assumption.\n        print(f'#undef {arguments.local_macro}')\n\
    \        if arguments.no_x86_simd:\n            skipped_defined_macros.add('M1UNE_FPS_HAS_X86_SIMD')\n\
    \            print('#define M1UNE_FPS_DISABLE_X86_SIMD 1')\n        expand_file(arguments.main_file)\n\
    \        if arguments.no_x86_simd:\n            print('#undef M1UNE_FPS_DISABLE_X86_SIMD')\n\
    \        source = buffer.getvalue()\n\n    output = source.encode('utf-8')\n \
    \   print(f'Expanded {len(output)} bytes', file=sys.stderr)\n    if arguments.compress:\n\
    \        from compressor import minify\n\n        compressed, _ = minify(source,\
    \ rename=not arguments.no_rename)\n        output = compressed.encode('utf-8')\n\
    \        print(f'Compressed {len(output)} bytes', file=sys.stderr)\n    sys.stdout.buffer.write(output)\n"
  dependsOn: []
  isVerificationFile: false
  path: expander.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: expander.py
layout: document
redirect_from:
- /library/expander.py
- /library/expander.py.html
title: expander.py
---
