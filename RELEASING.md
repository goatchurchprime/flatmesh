# Releasing flatmesh

The release artifacts are built on GitHub-hosted native runners. Do not upload
the wheel produced by the Nix development shell: it contains Nix-store runtime
paths and is only for local verification.

## One-time setup

1. Create the public GitHub repository `goatchurchprime/flatmesh` and push this
   source tree.
2. In the repository settings, create a protected GitHub environment named
   `pypi` and require manual approval for deployment.
3. In the PyPI account's **Publishing** page, add a pending trusted publisher:
   - project: `flatmesh`
   - owner: `goatchurchprime`
   - repository: `flatmesh`
   - workflow: `wheels.yml`
   - environment: `pypi`

PyPI currently has no project at the normalized name `flatmesh`, but the first
trusted publication is the definitive name-registration check.

## Candidate verification

1. Run the `build and publish` workflow manually. Manual runs build and test
   artifacts but do not publish them.
2. Download its wheel artifacts and install them into clean CPython
   environments on Linux, Windows, Intel macOS, and Apple Silicon macOS.
3. Install the wheel matching Blender's exact embedded Python version and run
   the Blender add-on smoke test.
4. Confirm the source archive contains `LICENSE`, `PROVENANCE.md`, the tests,
   and all C++ sources.

## Publish

Ensure `project.version` and `project(... VERSION ...)` agree, then create and
push the matching tag:

```console
git tag -s v0.1.0 -m "flatmesh 0.1.0"
git push origin v0.1.0
```

The tag workflow builds the source archive and all wheels, waits for approval
in the `pypi` environment, and publishes through short-lived OIDC credentials.
After publication, verify a clean installation with:

```console
python -m pip install flatmesh==0.1.0
python -c "import flatmesh; print(flatmesh.__version__)"
```

Do not reuse a version number: PyPI releases are immutable. Fixes require a new
version and tag.
