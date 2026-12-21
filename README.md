# hooklibs

hooklibs generates a tracing proxy for a Linux C shared library. A proxy
exports the functions your application expects. When the application calls one
of those functions, the proxy records its input arguments, calls the real
function once, and returns its result to the application. This lets you inspect
calls to a library without changing the application or the real library.

## How it works

```mermaid
sequenceDiagram
    participant App as Application
    participant Proxy as Generated proxy
    participant Trace as JSON Lines trace
    participant Library as Real shared library
    App->>Proxy: Call an exported function
    Proxy->>Trace: Record the input arguments
    Proxy->>Library: Forward the original arguments
    Library-->>Proxy: Return the result
    Proxy->>Trace: Record the result, errno, and configured outputs
    Proxy-->>App: Return the same result and errno
```

You describe the functions in a JSON manifest. hooklibs generates a C wrapper
for each function, and the compiler checks its signature against the real
library's header. You build the proxy with the filename and ELF SONAME expected
by the application, then select its directory with `LD_LIBRARY_PATH`.

On the first intercepted call, the proxy loads the real library from the
absolute path you supplied when generating it and resolves every function
listed in the manifest. The proxy passes the original arguments through,
including the original buffer pointers. The real library writes to those
buffers as usual. Tracing is enabled when you set `HOOKLIBS_TRACE` to a
regular file path.

## Try it

Run from the repository root on Linux with glibc. You need Python 3.10 or later,
GCC, GNU Make, and binutils. CI is configured for x86-64 and AArch64.

```sh
make demo
```

The demo builds the real `libsample.so.1`, builds its proxy in a separate
directory, and runs an example program through the proxy. The program prints
`bcd scaled=2.50 successful_calls=1`. In `build/trace.jsonl`, the first
`sample_shift` call shows three arguments. Its entry record contains the input
bytes `616263` (`abc`) and its exit record contains the updated bytes
`626364` (`bcd`).

Run `env -u LD_LIBRARY_PATH ./build/demo` to compare with the direct call.
Run `make test` to verify forwarding and trace behavior.

## Build a proxy for your library

### 1. Describe the functions

Use [the sample manifest](examples/sample.json) as a starting point. The
`header` field names the header to include. Each function has an exported
`name`, a `return` type, and its ordered `parameters`. Use `[]` for a function
with no parameters. Describe every export your application needs from the
library, and use the header for the deployed version of that library.

For example, the manifest entry below describes
`int sample_shift(unsigned char *buffer, size_t length, int delta)`.
The optional `capture` field requests a snapshot of `buffer` before and after
the call. The `length` field names the unsigned argument that gives the buffer
size in bytes.

```json
{
  "name": "sample_shift",
  "return": "int",
  "parameters": [
    {
      "name": "buffer",
      "type": "unsigned char *",
      "capture": {"direction": "inout", "length": "length"}
    },
    {"name": "length", "type": "size_t"},
    {"name": "delta", "type": "int"}
  ]
}
```

### 2. Generate, compile, and run

The commands below build a second proxy for the bundled sample. To use your own
library, substitute your program, manifest, header directory, and backing
library path. Use `readelf -d "$app"` to find the library name in the program's
`NEEDED` entries and set `soname` to that value. Keep the real library at the
absolute path embedded in the proxy.

```sh
make all

app=./build/demo
manifest=examples/sample.json
headers=examples
backend="$PWD/build/backend/libsample.so.1"
soname=libsample.so.1
output="$PWD/build/manual"

mkdir -p "$output"
./hooklibs.py --manifest "$manifest" --backend "$backend" --output "$output/proxy.c"
cc -std=gnu11 -Wall -Wextra -Wformat=2 -Werror -fPIC -shared \
   -I"$headers" "-Wl,-z,defs,-soname,$soname" \
   "$output/proxy.c" -o "$output/$soname" -ldl -pthread

LD_LIBRARY_PATH="$output" HOOKLIBS_TRACE="$output/trace.jsonl" "$app"
```

## Read the trace

The trace is an append-only JSON Lines file. Match a function's `enter` and
`exit` records using the three fields `pid`, `proxy`, and `call`. The
`function` field gives the exported symbol name.

| Phase | Fields |
| --- | --- |
| `enter` | `arguments` contains every parameter name and its value at entry. |
| `exit` | `return` is the function result, `errno` is its value immediately after the call, and `outputs` holds configured output snapshots. |

Integers and booleans are JSON values. Floating-point values are hexadecimal C
strings. Object pointers are addresses or `null`, and `void` results are
encoded as `null`. Interpret `errno` according to the real function's contract.

Pointer capture is opt-in. Set `direction` to `in` for entry, `out` for exit,
or `inout` for both. Each snapshot reports the address, requested size, up to 64
bytes of hexadecimal contents, and a status of `ok`, `truncated`, or
`unavailable`. Only configure capture for buffers whose contents are
initialized at the selected phase, including error returns. Arguments and
buffer contents can contain sensitive data. New trace files are created with
mode `0600`.

Forwarding continues if tracing is disabled, the trace file cannot be written,
or a buffer cannot be read. A missing backing library, a missing manifest
symbol, or a backing path that resolves to the proxy produces a diagnostic and
exits with status 127.

## Supported APIs

This release supports fixed-signature C functions using built-in integers,
booleans, floating-point values, and object pointers, including pointers to
named structs and unions. It supports `void` returns. It traces calls that
resolve to the generated exports.

The application, proxy, and backing library must use the same architecture and
compatible C ABI. Variadic functions, function pointers, by-value aggregates,
arbitrary typedefs, public data symbols, and ELF symbol versions are outside
this release's scope. Use the proxy for the lifetime of the process. Calls from
signal handlers, interposition on the tracing runtime itself, and callbacks
into the proxy during backing-library initialization are outside the supported
lifecycle.

Released under the [MIT License](LICENSE).
