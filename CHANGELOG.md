# Changelog

## 0.1.0

- Generate Linux C tracing proxies from a manifest and an API header.
- Log every declared argument before forwarding to the selected shared library.
  Record return values, `errno`, and configured output snapshots afterward.
- Include a source-built example and integration tests for forwarding,
  concurrent calls, trace failures, and ELF exports.

## Publishing

Verify `make test` and `make demo` on a clean checkout and confirm both Linux CI
jobs passed. Tag the release commit as `v0.1.0` and publish a GitHub Release from
that tag using the notes above. Distribute the tagged source archive.
