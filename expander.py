import argparse
import io
import os
import re
import sys
from contextlib import redirect_stdout
from dataclasses import dataclass

LIBRARY_ROOT = os.path.abspath(os.path.dirname(__file__))
LIBRARY_PARENT = os.path.dirname(LIBRARY_ROOT)
INCLUDE_PATHS = ('.', LIBRARY_ROOT, LIBRARY_PARENT)
GITHUB_SOURCE_ROOT = 'https://github.com/m1une/m1une_library/blob/main'
visited = set()
conditional_guards = {}
skipped_defined_macros = {'LOCAL'}


def line_marker_name(display_name):
    """
    Builds a diagnostic filename that is safe for syntax highlighters.

    Ace misparses a #line filename containing a path separator and can treat the
    following source line as part of a string. The filename is only used for
    diagnostics, so keep its path context with a separator that cannot trigger
    that tokenizer bug.
    """
    return re.sub(r'[/\\]+', '::', display_name).replace('"', "'")


def resolve_include(header, current_file_dir):
    """
    Finds the absolute path for a given header file.
    It first checks relative to the current file's directory,
    then checks the global include paths.
    """
    relative_path = os.path.join(current_file_dir, header)
    if os.path.isfile(relative_path):
        return os.path.abspath(relative_path)

    for path in INCLUDE_PATHS:
        full_path = os.path.join(path, header)
        if os.path.isfile(full_path):
            return os.path.abspath(full_path)
    return None


def library_source_url(path):
    """Returns the GitHub URL for a file inside this library repository."""
    relative_path = os.path.relpath(os.path.abspath(path), LIBRARY_ROOT)
    if relative_path == os.pardir or relative_path.startswith(os.pardir + os.sep):
        return None
    return f'{GITHUB_SOURCE_ROOT}/{relative_path.replace(os.sep, "/")}'


def macro_name(value):
    if not re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*', value):
        raise argparse.ArgumentTypeError('expected a C++ macro name')
    return value


def branch_condition(directive, expression):
    """Return True/False for known branches, or None to defer to the compiler."""
    if directive == 'else':
        return True
    expression = expression.replace('\\\n', '')
    expression = re.sub(r'/\*.*?\*/|//.*', ' ', expression, flags=re.DOTALL).strip()
    if directive.endswith('def'):
        if expression in skipped_defined_macros:
            return directive.endswith('ndef')
        return None

    # Match the whole expression. In particular, defined(LOCAL) || FEATURE
    # must still depend on FEATURE in the submission.
    match = re.fullmatch(
        r'(!?)\s*(?:defined\s*\(\s*(\w+)\s*\)|defined\s+(\w+)|(\w+))',
        expression,
    )
    if match and any(name in skipped_defined_macros for name in match.groups()[1:]):
        return bool(match[1])
    return None


@dataclass
class Conditional:
    parent_seen: set
    done: bool = False       # A branch is guaranteed to match, or the parent is skipped.
    skip: bool = False       # Discard the current branch.
    emitted: bool = False    # An unresolved condition needs a matching #endif.


# Only a newline outside these tokens can begin a new directive. Keep the
# original spelling (including raw-string payloads) for the compiler.
LOGICAL_LINE_TOKEN = re.compile(
    r'//(?:\\\n|[^\n])*|/\*[\s\S]*?\*/'
    r'|(?:u8|[LuU])?R"(?P<delimiter>[^\s()\\]{0,16})\([\s\S]*?\)(?P=delimiter)"'
    r'|"(?:\\[\s\S]|[^"\\\n])*"'
    r"|(?<!\w)(?:u8|[LuU])?'(?:\\[\s\S]|[^'\\\n])*'"
    r'|\\\n|\n'
)


# A block comment can appear anywhere whitespace is allowed around a
# directive. Stop at the first closing delimiter, even on a multi-line input.
PP_SPACE = r'(?:\s|/\*(?:[^*]|\*(?!/))*\*/|\\\n)*'
CONDITIONAL_DIRECTIVE = re.compile(rf'{PP_SPACE}#{PP_SPACE}(if|ifdef|ifndef|elif|elifdef|elifndef|else|endif)\b')
LOCAL_INCLUDE = re.compile(rf'{PP_SPACE}#{PP_SPACE}include{PP_SPACE}"([^"]+)"')


def logical_lines(source):
    """Group physical lines without losing original line numbers for #line."""
    lines = []
    start = 0
    for token in LOGICAL_LINE_TOKEN.finditer(source):
        if token[0] != '\n':
            continue
        line = source[start:token.end()]
        lines.append(line)
        lines.extend([''] * (line.count('\n') - 1))
        start = token.end()
    if start < len(source):
        lines.append(source[start:] + '\n')
    return lines


def include_guard_lines(lines):
    """Strip an include guard only if it encloses the entire file."""
    for i, line in enumerate(lines):
        if line.strip() == '#pragma once':
            return {i}

    nonempty = (i for i, line in enumerate(lines) if line.strip())
    first, second = next(nonempty, None), next(nonempty, None)
    if second is None:
        return set()
    guard = re.match(r'\s*#\s*ifndef\s+(\w+)\b', lines[first])
    define = re.match(r'\s*#\s*define\s+(\w+)\b', lines[second])
    if not guard or not define or guard[1] != define[1]:
        return set()

    depth = 1
    for i in nonempty:
        match = CONDITIONAL_DIRECTIVE.match(lines[i])
        if not match:
            continue
        if match[1].startswith('if'):
            depth += 1
        elif match[1] == 'endif':
            depth -= 1
            if depth == 0:
                if next(nonempty, None) is None:
                    return {first, second, i}
                return set()
        elif depth == 1:
            return set()  # An outer #else or #elif is not an include guard.
    return set()


def submission_lines(numbered_lines, seen):
    """Remove local branches while preserving unresolved conditional chains."""
    stack = []
    for i, line in numbered_lines:
        match = CONDITIONAL_DIRECTIVE.match(line)
        if not match:
            if not stack or not stack[-1].skip:
                yield i, line, seen
            continue

        directive = match[1]
        if directive.startswith('if'):
            stack.append(Conditional(seen, done=bool(stack and stack[-1].skip)))
        elif not stack:
            yield i, line, seen  # Let the compiler diagnose unmatched directives.
            continue

        frame = stack[-1]
        if directive == 'endif':
            stack.pop()
            seen = frame.parent_seen
            if frame.emitted:
                yield i, line, seen
            continue

        condition = branch_condition(directive, line[match.end():])
        frame.skip = frame.done or condition is False
        if frame.skip:
            continue
        frame.done = condition is True
        if frame.done:
            if not frame.emitted:
                continue
            if directive != 'else':
                line = '#else\n'
        else:
            if not frame.emitted and directive.startswith('elif'):
                line = '#' + directive[2:] + line[match.end():]
            frame.emitted = True

        # An include in one possible branch is not guaranteed in another.
        seen = frame.parent_seen.copy()
        yield i, line, seen


def expand_file(path, display_name=None, mention_source=False, seen=None):
    """Recursively inline local includes and remove redundant guards."""
    if seen is None:
        seen = visited
    abs_path = os.path.abspath(path)
    if abs_path in seen:
        return
    seen.add(abs_path)

    # A conditionally included file may also be needed later. Let the
    # compiler deduplicate those copies, including headers using pragma once.
    if seen is not visited and abs_path not in conditional_guards:
        conditional_guards[abs_path] = f'M1UNE_EXPANDED_HEADER_{len(conditional_guards)}'
    guard = conditional_guards.get(abs_path)
    if guard:
        print(f'#ifndef {guard}')
        print(f'#define {guard}')

    if display_name is None:
        display_name = os.path.relpath(path, LIBRARY_ROOT)
    marker_name = line_marker_name(display_name)

    print(f'// BEGIN: {display_name}')
    if mention_source:
        source_url = library_source_url(abs_path)
        if source_url:
            print(f'// Source: {source_url}')

    with open(path, encoding='utf-8') as f:
        lines = logical_lines(f.read())

    lines_to_skip = include_guard_lines(lines)
    first_line_emitted = False
    current_file_dir = os.path.dirname(path)
    source = ((i, line) for i, line in enumerate(lines) if line and i not in lines_to_skip)
    for i, line, branch_seen in submission_lines(source, seen):
        if not first_line_emitted:
            print(f'#line {i + 1} "{marker_name}"')
            first_line_emitted = True

        m = LOCAL_INCLUDE.match(line)
        if m:
            header = m.group(1)
            resolved = resolve_include(header, current_file_dir)
            if resolved:
                expand_file(resolved, header, mention_source=True, seen=branch_seen)
                next_line = i + 1 + line.count("\n")
                print(f'#line {next_line} "{marker_name}"')
            else:
                print(f'{path}:{i + 1}: warning: include not found: "{header}"',
                      file=sys.stderr)
                print(line, end='')
        else:
            print(line, end='')

    print(f'// END: {display_name}')
    if guard:
        print(f'#endif  // {guard}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(
        description='Inline local C++ headers into a submission source.'
    )
    parser.add_argument(
        '--local-macro', type=macro_name, default='LOCAL', metavar='NAME',
        help='treat NAME as undefined for submission (default: LOCAL)',
    )
    parser.add_argument(
        '--compress',
        action='store_true',
        help='compress the expanded source using compressor.py',
    )
    parser.add_argument(
        '--no-x86-simd',
        action='store_true',
        help='omit code guarded by M1UNE_FPS_HAS_X86_SIMD',
    )
    parser.add_argument(
        '--no-rename', action='store_true',
        help='keep identifiers unchanged when using --compress',
    )
    parser.add_argument('main_file', help='the C++ source file to expand')
    arguments = parser.parse_args()
    if arguments.no_rename and not arguments.compress:
        parser.error('--no-rename requires --compress')

    skipped_defined_macros = {arguments.local_macro}
    with io.StringIO() as buffer, redirect_stdout(buffer):
        # Leave compound expressions to the preprocessor with the same assumption.
        print(f'#undef {arguments.local_macro}')
        if arguments.no_x86_simd:
            skipped_defined_macros.add('M1UNE_FPS_HAS_X86_SIMD')
            print('#define M1UNE_FPS_DISABLE_X86_SIMD 1')
        expand_file(arguments.main_file)
        if arguments.no_x86_simd:
            print('#undef M1UNE_FPS_DISABLE_X86_SIMD')
        source = buffer.getvalue()

    output = source.encode('utf-8')
    print(f'Expanded {len(output)} bytes', file=sys.stderr)
    if arguments.compress:
        from compressor import minify

        compressed, _ = minify(source, rename=not arguments.no_rename)
        output = compressed.encode('utf-8')
        print(f'Compressed {len(output)} bytes', file=sys.stderr)
    sys.stdout.buffer.write(output)
