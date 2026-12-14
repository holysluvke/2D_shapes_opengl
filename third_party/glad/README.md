# GLAD

Generated with [GLAD](https://github.com/Dav1dde/glad) 2.0.8 for OpenGL 3.3
Core, without extensions. The generated files are included so that building
the application does not require Python or the GLAD generator.

To regenerate (only when changing the supported OpenGL API):

```bash
python -m pip install glad2==2.0.8
python -m glad --api gl:core=3.3 --extensions= --out-path third_party/glad --reproducible c
```

Run the generator from the repository root. See `LICENSE` and the license
notices in the generated files for third-party licensing information.
