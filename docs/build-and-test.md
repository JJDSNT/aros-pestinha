# Build and test baseline

P0 contains source inspection and documents. No Pestinha binary or runtime trace exists. Use a standalone C cross-build for the first probe, with no mandatory Python, Qt, NumPy, network or model assets.

The starting environment is hosted non-SMP x86_64 AROS at cf305037adbc34dbe47cc1777f2a560eda58232d, GCC 10.5.0 targeting x86_64-aros, and the matching Developer tree used for D4/E5. Check -dumpmachine, -dumpfullversion and -print-file-name=startup.o, with explicit --sysroot for the image SDK. Stage into a disposable hosted Workbench tree and record source, image, SDK, driver, executable and runtime settings. [Matched SDK control](https://github.com/JJDSNT/aros-inference/blob/117dfc0/docs/e5-failure-investigation.md)

- Record scripted frame and input latency (P50/P95/max), missed deadlines, uptime and idle/active CPU. Report host wall time and RSS separately from guest measurements.
- Record guest free memory and largest block before start, at steady state and after close. Track live tasks, ports, signals and held requests where observable. Distinguish configured stack from measured high-water.
- Compare native-only, agents, inference and MCP profiles with the same UI fixture. Exercise absent modules, malformed preferences, exhausted credits, unavailable provider, cancellation and repeated restart.
- Record Workbench screenshots and event logs for composition and click-through. Keep independent SDKs, SMP, physical m68k, forced task death, full-path stack and secure/async TLS outside current claims.
