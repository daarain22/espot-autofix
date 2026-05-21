from conans import python_requires
# from conans.tools import load
import re


base = python_requires("PSECBasePackage/0.5")

class WdgSApl_qualityConanFile(base.get_package_base()):
    name = "WdgSApl_quality"

    exports_sources = {"quality_container/*"}
    
    def get_version():
        try:
            content = load("_metadata/mic/types.mic")
            version = re.search("deliveryVersion = (.*)", content).group(1)
            version.strip()
            return version
        except Exception as e:
            return "no mic file found"

    version = get_version()

    def package(self):
        self.copy("*",dst="", src="quality_container", keep_path=True)
