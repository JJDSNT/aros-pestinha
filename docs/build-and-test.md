# Build and test baseline

Build the standalone P1 executable with the matched SDK:

```sh
export AROS_CC=/path/to/x86_64-aros-gcc
export AROS_DEVELOPER=/path/to/AROS/Developer
sh scripts/build.sh
```

Stage build/Kitty in C: on a writable scratch image. From an AROS shell,
run `C:Kitty auto` for composition with a conventional fallback, or
select `alpha` or `plain` explicitly. Left-click for a reaction, drag the
body in alpha mode or the title bar in plain mode. Middle click or H
requests a two-second hide. Use the close control in either profile, or Escape while focused. The default
position file is ENVARC:Kitty.prefs. A second argument selects a scratch
preferences file. A third argument is an optional test tick limit.

Run the paired Xvfb control on a fresh copy of the same hosted Workbench
image. The runner writes the scratch startup and creates a new evidence
directory. It expects an 800×600 Workbench at display origin.

```sh
xvfb-run -a -s "-screen 0 1024x768x24 -nolisten tcp" \
    sh tests/workbench.sh /path/to/scratch-AROS /path/to/new-evidence
```


The starting environment is hosted non-SMP x86_64 AROS at cf305037adbc34dbe47cc1777f2a560eda58232d, GCC 10.5.0 targeting x86_64-aros, and the matching Developer tree used for D4/E5. Check -dumpmachine, -dumpfullversion and -print-file-name=startup.o, with explicit --sysroot for the image SDK. Stage into a disposable hosted Workbench tree and record source, image, SDK, driver, executable and runtime settings. [Matched SDK control](https://github.com/JJDSNT/aros-inference/blob/117dfc0/docs/e5-failure-investigation.md)

- Record scripted frame and input latency (P50/P95/max), missed deadlines, uptime and idle/active CPU. Report host wall time and RSS separately from guest measurements.
- Record guest free memory and largest block before start, at steady state and after close. Track live tasks, ports, signals and held requests where observable. Distinguish configured stack from measured high-water.
- Compare native-only, agents, inference and MCP profiles with the same UI fixture. Exercise absent modules, malformed preferences, exhausted credits, unavailable provider, cancellation and repeated restart.
- Record Workbench screenshots and event logs for composition and click-through. Keep independent SDKs, SMP, physical m68k, forced task death, full-path stack and secure/async TLS outside current claims.

For the optional agent modes build with AGENTS_INCLUDE pointing at
the generated D4-stage include tree. The fourth CLI argument accepts
`direct`, `d1`, `d2` or the qualification-only `d2-probe`.
The latter runs a synthetic deferred operation with controlled
packet ownership. [P2 procedure and profile](p2-agent-qualification.md)
