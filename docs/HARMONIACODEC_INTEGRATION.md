# HarmoniaCodec-Music integration

## Scope

Blackout Street integrates the owner's `ljrseals-dev/HarmoniaCodec-Music`
repository as an **optional, offline audio-asset research tool**. It is not
linked into Hammer, Unreal Engine, the packaged game, or the runtime audio
thread.

The integration preserves the source project as a separate repository and
checks it out at the immutable source commit:

- Repository: https://github.com/ljrseals-dev/HarmoniaCodec-Music
- Pinned commit: `2e1aad18f76310c8d2c6dcef4bd7c0d08c8fb221`
- Install location: `External/HarmoniaCodec-Music/` (ignored by Git)
- License: upstream declares MIT; retain its license and notices.

## Install

From the BlackoutStreet-Hammer repository root:

```bash
bash tools/install_harmoniacodec.sh
```

The installer explicitly clones the pinned source revision. It does not
install Python packages, fetch model weights, train a model, modify Unreal
configuration, or run during normal CMake/Unreal builds.

Create and activate a dedicated Python environment separately, then install
the dependencies declared by the upstream `pyproject.toml`. The documented
reference path requires Python 3.9+, NumPy, and SciPy; SoundFile is optional
for audio-file operations. PyTorch/Torchaudio are optional neural-development
dependencies and are not required by the reference-codec verification path.

## Verify the reference implementation

With the dedicated environment active:

```bash
bash tools/verify_harmoniacodec.sh
```

The script checks the pinned Git commit, imports NumPy/SciPy, runs the upstream
expanded reference-codec self-test, and prints the upstream model-status
report. It does not run neural training or claim perceptual quality.

## Unreal asset handoff

The supported boundary for this milestone is file-based and offline:

1. Prepare only audio that the project owner has rights to use.
2. Run HarmoniaCodec commands manually in its own checkout and environment.
3. Decode/export a candidate to a conventional WAV file using the upstream
   CLI and inspect/listen to it outside Unreal.
4. Import an approved WAV as an ordinary Unreal audio asset.
5. Keep the original source, generated file, codec commit, command, sample
   rate, channel count, and review outcome in the asset's provenance notes.

Do not route codec inference, Python, file I/O, or model loading through
Unreal's real-time audio callback. Do not use generated audio in a shipping
build until it has been trained/validated and approved through listening and
technical review.

## Explicit limitations

The upstream project describes itself as a research scaffold. Its repository
does not ship trained codec or synthesis weights or listening-test evidence.
Its causal transposed-convolution streaming decoder remains marked unverified;
the full decoder streaming-equivalence test is an upstream acceptance gate.
The neural codec training path also has a documented blocker. Therefore:

- no runtime UE5 plugin or C++ ABI is introduced by this integration;
- no claim is made that HarmoniaCodec is a production streaming codec;
- no trained-model, singing-synthesis, or perceptual-quality capability is
  enabled by merely installing its source;
- no HLS, DASH, WebRTC, RTP, or broadcast transport is added;
- the existing Hammer audio cue contract and Unreal audio system remain
  unchanged.

## Removal

Because the checkout is ignored and kept outside tracked source, remove the
local `External/HarmoniaCodec-Music/` directory to uninstall it. This does not
change the upstream HarmoniaCodec-Music repository.
