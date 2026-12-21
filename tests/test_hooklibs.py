import errno
import json
import os
from pathlib import Path
import platform
import resource
import shlex
import subprocess
import sys
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[1]
DEMO = ROOT / "build/demo"
PROXY = ROOT / "build/proxy/libsample.so.1"
BACKEND = ROOT / "build/backend/libsample.so.1"
GENERATOR = ROOT / "hooklibs.py"
MANIFEST = ROOT / "examples/sample.json"


class HooklibsTest(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory(prefix="hooklibs-test-")
        self.addCleanup(temporary.cleanup)
        self.directory = Path(temporary.name)
        self.trace = self.directory / "trace.jsonl"

    def run_demo(self, *args, proxy=PROXY, trace=None, limit=None):
        environment = os.environ.copy()
        for name in ("LD_PRELOAD", "LD_LIBRARY_PATH", "HOOKLIBS_TRACE"):
            environment.pop(name, None)
        if proxy:
            environment["LD_LIBRARY_PATH"] = str(proxy.parent)
        if trace is not None:
            environment["HOOKLIBS_TRACE"] = str(trace)
        return subprocess.run(
            [DEMO, *args], env=environment, capture_output=True, text=True,
            timeout=10, preexec_fn=limit,
        )

    def read_trace(self):
        return [json.loads(line) for line in self.trace.read_text().splitlines()]

    def generate(self, manifest=MANIFEST, backend=BACKEND, output=None):
        return subprocess.run(
            [
                sys.executable, GENERATOR, "--manifest", manifest, "--backend", backend,
                "--output", output or self.directory / "proxy.c",
            ],
            capture_output=True, text=True, timeout=10,
        )

    def compile(self, *args):
        compiler = shlex.split(os.environ.get("CC", "cc"))
        return subprocess.run(
            [*compiler, "-std=gnu11", "-Wall", "-Wextra", "-Werror", *args],
            capture_output=True, text=True, timeout=10,
        )

    def compile_proxy(self, source, output):
        return self.compile(
            "-shared", "-fPIC", "-Wl,-z,defs,-soname,libsample.so.1",
            "-I", ROOT / "examples", source, "-o", output, "-ldl", "-pthread",
        )

    def save_manifest(self, change):
        manifest = json.loads(MANIFEST.read_text())
        change(manifest)
        path = self.directory / "custom.json"
        path.write_text(json.dumps(manifest))
        return path

    def test_proxy_matches_direct_call_and_logs_input_before_mutation(self):
        baseline = self.run_demo(proxy=None)
        proxied = self.run_demo(trace=self.trace)
        self.assertEqual((baseline.returncode, baseline.stdout, baseline.stderr),
                         (0, "bcd scaled=2.50 successful_calls=1\n", ""))
        self.assertEqual((proxied.returncode, proxied.stdout, proxied.stderr),
                         (baseline.returncode, baseline.stdout, baseline.stderr))
        events = self.read_trace()
        self.assertEqual(len(events), 16)
        for index, (entry, exit_event) in enumerate(zip(events[::2], events[1::2]), 1):
            self.assertEqual((entry["pid"], entry["proxy"], entry["function"], entry["call"]),
                             (exit_event["pid"], exit_event["proxy"], exit_event["function"], index))
            self.assertEqual((entry["phase"], exit_event["phase"]), ("enter", "exit"))
            self.assertEqual(exit_event["call"], index)

        arguments = events[0]["arguments"]
        self.assertEqual(set(arguments), {"buffer", "length", "delta"})
        self.assertEqual((arguments["length"], arguments["delta"]), (3, 1))
        self.assertEqual(arguments["buffer"]["hex"], "616263")
        self.assertEqual(events[1]["outputs"]["buffer"]["hex"], "626364")
        self.assertEqual(events[1]["errno"], errno.EDOM)
        self.assertEqual(events[2]["arguments"]["buffer"]["status"], "unavailable")
        self.assertEqual((events[3]["return"], events[3]["errno"]), (-1, errno.EINVAL))
        self.assertEqual(events[4]["arguments"]["pointer"], events[5]["return"])
        self.assertIsNone(events[6]["arguments"]["pointer"])
        self.assertIsNone(events[7]["return"])
        self.assertEqual(float.fromhex(events[8]["arguments"]["value"]), 1.25)
        self.assertIs(events[8]["arguments"]["enabled"], True)
        self.assertEqual(float.fromhex(events[9]["return"]), 2.5)
        self.assertEqual(events[11]["return"], 1)
        self.assertEqual(events[12]["arguments"], {})
        self.assertIsNone(events[13]["return"])
        self.assertEqual(events[15]["return"], 0)

    def test_concurrent_first_call_and_paired_records(self):
        run = self.run_demo("--threads", trace=self.trace)
        self.assertEqual((run.returncode, run.stdout, run.stderr),
                         (0, "threads forwarded 200 calls\n", ""))
        calls = {}
        for event in self.read_trace():
            key = (event["pid"], event["proxy"], event["call"])
            calls.setdefault(key, []).append(event["phase"])
        self.assertEqual(len(calls), 201)
        self.assertTrue(all(phases == ["enter", "exit"] for phases in calls.values()))

    def test_buffer_capture_is_bounded(self):
        run = self.run_demo("--buffer", trace=self.trace)
        self.assertEqual((run.returncode, run.stderr), (0, ""))
        entry, exit_event = self.read_trace()
        for buffer in (entry["arguments"]["buffer"], exit_event["outputs"]["buffer"]):
            self.assertEqual(buffer["status"], "truncated")
            self.assertEqual(buffer["size"], 65)
            self.assertEqual(len(buffer["hex"]), 128)

    def test_unavailable_trace_sink_does_not_change_forwarding(self):
        fifo = self.directory / "fifo"
        os.mkfifo(fifo)
        baseline = self.run_demo(proxy=None)
        for sink in (None, self.directory, self.directory / "missing" / "trace", fifo):
            with self.subTest(sink=sink):
                run = self.run_demo(trace=sink)
                self.assertEqual((run.returncode, run.stdout, run.stderr),
                                 (baseline.returncode, baseline.stdout, baseline.stderr))

    def test_write_failure_does_not_deliver_file_size_limit_signal(self):
        def limit_file_writes():
            resource.setrlimit(resource.RLIMIT_FSIZE, (0, 0))

        run = self.run_demo(trace=self.trace, limit=limit_file_writes)
        self.assertEqual((run.returncode, run.stdout, run.stderr),
                         (0, "bcd scaled=2.50 successful_calls=1\n", ""))
        self.assertEqual(self.trace.read_bytes(), b"")

    def test_invalid_manifest_leaves_existing_output_untouched(self):
        output = self.directory / "proxy.c"
        run = self.generate(output=output)
        self.assertEqual(run.returncode, 0, run.stderr)
        previous = output.read_bytes()
        manifest = self.save_manifest(
            lambda spec: spec["functions"][0]["parameters"].append({"name": "extra", "type": "..."})
        )
        run = self.generate(manifest, output=output)
        self.assertEqual(run.returncode, 1)
        self.assertIn("unsupported C type", run.stderr)
        self.assertEqual(output.read_bytes(), previous)

    def test_capture_requires_unsigned_length_argument(self):
        manifest = self.save_manifest(
            lambda spec: spec["functions"][0]["parameters"][0]["capture"].update(length="delta")
        )
        run = self.generate(manifest)
        self.assertEqual(run.returncode, 1)
        self.assertIn("must name an unsigned parameter", run.stderr)
        self.assertFalse((self.directory / "proxy.c").exists())

    def test_generator_refuses_to_replace_handwritten_source(self):
        output = self.directory / "proxy.c"
        output.write_text("/* handwritten */\n")
        run = self.generate(output=output)
        self.assertEqual(run.returncode, 1)
        self.assertIn("refusing to overwrite", run.stderr)
        self.assertEqual(output.read_text(), "/* handwritten */\n")

    def test_header_signature_mismatch_fails_the_build(self):
        manifest = self.save_manifest(
            lambda spec: spec["functions"][0]["parameters"][2].update(type="long")
        )
        run = self.generate(manifest)
        self.assertEqual(run.returncode, 0, run.stderr)
        build = self.compile_proxy(self.directory / "proxy.c", self.directory / "wrong.so")
        self.assertNotEqual(build.returncode, 0)
        self.assertIn("manifest signature differs from header for sample_shift", build.stderr)

    def test_missing_backend_or_symbol_fails_with_diagnostic(self):
        incomplete_source = self.directory / "incomplete.c"
        incomplete_source.write_text("int unrelated(void) { return 1; }\n")
        incomplete = self.directory / "incomplete.so"
        build = self.compile("-shared", "-fPIC", incomplete_source, "-o", incomplete)
        self.assertEqual(build.returncode, 0, build.stderr)

        proxy = self.directory / PROXY.name
        for backend, message in (
            (self.directory / "missing.so", "missing.so"),
            (incomplete, "sample_shift"),
            (proxy, "backing library resolves to the proxy itself"),
        ):
            with self.subTest(backend=backend):
                run = self.generate(backend=backend)
                self.assertEqual(run.returncode, 0, run.stderr)
                build = self.compile_proxy(self.directory / "proxy.c", proxy)
                self.assertEqual(build.returncode, 0, build.stderr)
                run = self.run_demo(proxy=proxy)
                self.assertEqual(run.returncode, 127)
                self.assertIn(message, run.stderr)

    def test_native_elf_and_exports_match_backend(self):
        def inspect(flag, path):
            return subprocess.check_output(["readelf", flag, "--wide", path], text=True, timeout=10)

        def machine(path):
            return next(line.split(":", 1)[1].strip()
                        for line in inspect("--file-header", path).splitlines() if "Machine:" in line)

        def exports(path):
            names = set()
            for line in inspect("--dyn-syms", path).splitlines():
                fields = line.split()
                if len(fields) >= 8 and fields[3:6] == ["FUNC", "GLOBAL", "DEFAULT"] and fields[6] != "UND":
                    names.add(fields[7])
            return names

        native = {"aarch64": "AArch64", "x86_64": "Advanced Micro Devices X86-64"}
        self.assertEqual(machine(PROXY), native[platform.machine()])
        self.assertEqual(machine(PROXY), machine(BACKEND))
        self.assertEqual(machine(PROXY), machine(DEMO))
        self.assertEqual(exports(PROXY), exports(BACKEND))
        expected = {function["name"] for function in json.loads(MANIFEST.read_text())["functions"]}
        self.assertEqual(exports(PROXY), expected)
