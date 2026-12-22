"""Run each range workload in a separate process and check its answers."""
import statistics
import subprocess
import sys

groups = {
    "rmq": ["linear", "sparse", "seg"],
    "sum": ["bit", "seg"],
    "kth": ["wm", "frequency", "persistent"],
    "rect": ["wm", "bit"],
    "affine": ["lazy", "dynamic", "persistent"],
}
for task, variants in groups.items():
    expected = None
    for variant in variants:
        mode = f"{task}-{variant}"
        times, memory = [], []
        for _ in range(5):
            output = subprocess.check_output([sys.argv[1], "compare", mode], text=True)
            result = dict(field.split("=") for field in output.split())
            if expected is None:
                expected = result["checksum"]
            if expected != result["checksum"]:
                sys.exit(f"{mode}: checksum mismatch")
            times.append(float(result["ms"]))
            memory.append(float(result["peak_MiB"]))
        print(f"{mode:20} {statistics.median(times):8.2f} ms {statistics.median(memory):7.2f} MiB", flush=True)
