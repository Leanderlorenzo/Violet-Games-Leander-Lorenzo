# VioletOS games

Download both bundles and install each with Violet Agent. Both games run offline on the phone. Close any running version before updating the same tile.

| Game | Download | Source |
| --- | --- | --- |
| Mulholland Drive · Crossfire | [Performance v1.0.0](https://github.com/Leanderlorenzo/Mulholland-Drive-VioletOS/releases/download/v1.0.0/mulholland-d.vbdl) | [25c952b](https://github.com/Leanderlorenzo/Mulholland-Drive-VioletOS/tree/25c952b13e3874c3966cb1d36f0ad2b7661f335e) |
| Dead West | [v1.2.1](https://github.com/Leanderlorenzo/Dead-West-Violet-OS/releases/download/v1.2.1/dead-west.vbdl) | [b632644](https://github.com/Leanderlorenzo/Dead-West-Violet-OS/tree/b632644837abbef1c7d8b14b8218bb6867b8c38b) |

Mulholland Drive renders the street at 576 × 1280 and the HUD at 720 × 1600. Dead West keeps the 720 × 1600 playfield and reduces stalls during fire, sway and hit effects.

## From a checkout

Dead West is ready to install. Mulholland Drive is stored in two parts. From this folder, run the following commands on macOS or Linux to assemble it and check both bundles against their release hashes.

```sh
cat parts/mulholland-d.vbdl.part0 parts/mulholland-d.vbdl.part1 > mulholland-d.vbdl
shasum -a 256 -c SHA256SUMS
```

Install `mulholland-d.vbdl` and `dead-west.vbdl` after both checks return `OK`.

## Build from source

From the repository root, run `git submodule update --init --recursive -- violetos/source`. Each submodule is pinned to the corresponding release. Follow the README in each source folder to rebuild with the Violet Agent toolchain.
