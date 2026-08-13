# FBX Import (Assimp)

Adds `.fbx` as an importable model format in StarEngine's Content Browser.

Dropping in or browsing for a `.fbx` file converts it to `.glb` (via Assimp's native FBX reader
and glTF2 exporter) and hands it straight to the engine's existing
`.glb` import pipeline. Mesh, skeleton, and bone animation import exactly like a native `.glb`
would, because by the time the engine sees it, it *is* one.

The converted `.glb` — not the original `.fbx` — is what gets vendored into your project's
`Content/_Source` folder and shown in the Content Browser.

## Installing

This is an [Editor Module](https://github.com/SirDiabo/StarEngine) — install it either into a
single project's `Modules/` folder, or engine-wide via the Module Browser's "Add to the Engine"
option so every project can use it.

From the Module Browser, either:
- paste `SirDiabo/StarEngine-FBXImportAssimp` into "Import from Repository", or
- pick it from the catalog once it's listed there.

Or manually:

```
git clone --recurse-submodules https://github.com/SirDiabo/StarEngine-FBXImportAssimp.git Modules/FBXImportAssimp
```

then rebuild the engine. This module is editor-only — it never compiles into packaged games, so
it has no effect on shipped build size or dependencies.

## License

This module is provided under the same terms as the rest of StarEngine. It vendors
[Assimp](https://github.com/assimp/assimp) (3-Clause BSD) as a git submodule; see
`THIRD_PARTY_LICENSES` for details.
