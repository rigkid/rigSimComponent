# rigSimComponent

![preview](examples/simdata/img/preview.png)

Sim PODs. Data only.

`CRigidbody` speaks `rig.sim.rigidbody` (launch velocity, mass, drag, optional gravity). Cloth, wind, plane, and shape are `x.rigkit.sim.*` extensions. Creators live in `rig::sim`. Step is **rigPhysics**; Jolt is **rigJolt**.

```bash
cmake -S examples/simdata -B examples/simdata/build
cmake --build examples/simdata/build --target simdata
```

[API/docs](https://rigkid.github.io/rigSimComponent/)
