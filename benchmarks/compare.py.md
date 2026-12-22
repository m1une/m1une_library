---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: py
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/python.py\"\
    , line 96, in bundle\n    raise NotImplementedError\nNotImplementedError\n"
  code: "\"\"\"Run each range workload in a separate process and check its answers.\"\
    \"\"\nimport statistics\nimport subprocess\nimport sys\n\ngroups = {\n    \"rmq\"\
    : [\"linear\", \"sparse\", \"seg\"],\n    \"sum\": [\"bit\", \"seg\"],\n    \"\
    kth\": [\"wm\", \"frequency\", \"persistent\"],\n    \"rect\": [\"wm\", \"bit\"\
    ],\n    \"affine\": [\"lazy\", \"dynamic\", \"persistent\"],\n}\nfor task, variants\
    \ in groups.items():\n    expected = None\n    for variant in variants:\n    \
    \    mode = f\"{task}-{variant}\"\n        times, memory = [], []\n        for\
    \ _ in range(5):\n            output = subprocess.check_output([sys.argv[1], \"\
    compare\", mode], text=True)\n            result = dict(field.split(\"=\") for\
    \ field in output.split())\n            if expected is None:\n               \
    \ expected = result[\"checksum\"]\n            if expected != result[\"checksum\"\
    ]:\n                sys.exit(f\"{mode}: checksum mismatch\")\n            times.append(float(result[\"\
    ms\"]))\n            memory.append(float(result[\"peak_MiB\"]))\n        print(f\"\
    {mode:20} {statistics.median(times):8.2f} ms {statistics.median(memory):7.2f}\
    \ MiB\", flush=True)\n"
  dependsOn: []
  isVerificationFile: false
  path: benchmarks/compare.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/compare.py
layout: document
redirect_from:
- /library/benchmarks/compare.py
- /library/benchmarks/compare.py.html
title: benchmarks/compare.py
---
