# Regression override for TS-PRBLOCK / WdgSApl.
# Keep this recipe valid so initialize can read metadata, but fail during build.

from conan import ConanFile


class BrokenConanFile(ConanFile):
    name = "regression-broken"
    version = "0.0.1"

    def build(self):
        raise RuntimeError("Intentional SWBuild failure for TS-PRBLOCK")
