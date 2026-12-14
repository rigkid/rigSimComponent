# rigSimComponent

![preview](examples/simdata/img/preview.png)

Sim PODs. Data only.

`CRigidbody` speaks `rig.sim.rigidbody` (launch velocity, mass, drag, optional gravity). `CParticleEmitter` speaks `rig.sim.particle_emitter` (rate, lifetime, maxParticles, shapes, colours, optional gravity/seed). Cloth, wind, plane, and shape are `x.rigkit.sim.*` extensions. Creators live in `rig::sim`. Rigid/cloth step is **rigPhysics** / **rigJolt**; particle step and GPU present are **rigParticles**.

```bash
cmake -S examples/simdata -B examples/simdata/build
cmake --build examples/simdata/build --target simdata
```

## Style

Format first-party `src/` and `examples/` with clang-format before commit (never `third_party/`).

```bash
./tools/format.sh
./tools/install-hooks.sh    # once per clone - pre-commit formats staged C/C++
```

Hooks only look for `clang-format` on PATH and warn, without formatting, when it is missing. Put it on PATH:

- **Windows:** install [LLVM](https://github.com/llvm/llvm-project/releases) (enable "Add LLVM to the system PATH"), or `winget install LLVM.LLVM`, then open a new shell. Confirm: `clang-format --version`.
- **macOS:** `brew install clang-format`
- **Linux:** `sudo apt install clang-format`

From a RigKit host checkout, `./tools/install-hooks.sh` wires every pack repo. Full policy: [RigKit packs Style](https://github.com/rigkid/RigKit/blob/main/packs/README.md#style).

[API/docs](https://rigkid.github.io/rigSimComponent/)
