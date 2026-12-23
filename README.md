# VocalChainVST

JUCE-based audio plugin project that builds VST3 and Standalone on Windows, and
VST3, Audio Unit (AU), and Standalone on macOS. Logic Pro uses the AU build.

## Build

CMake fetches JUCE 8.0.8 during configuration:

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

On macOS, build a universal binary with:

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build build --config Release
```

The de-esser and ping-pong delay classes are scaffolds and currently pass audio
through unchanged. Place the optional background image at
`Source/Assets/scratchoff_gui.png` when it is available.
