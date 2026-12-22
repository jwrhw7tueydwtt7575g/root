"""Generate a Doxygen reference page from ROOT's boolean build options."""

import re
from html import escape
from pathlib import Path


def read_options(source):
    # ROOT_BUILD_OPTION puts the default before the help text, option after it.
    for match in re.finditer(r'^\s*(?:ROOT_BUILD_OPTION|option)\(\s*([\w-]+)\s+(?:\w+\s+)?"([^"]+)"', source, re.M):
        name, description = match.groups()
        if not name.startswith("_"):
            yield name, description


if __name__ == "__main__":
    source = Path(__file__).resolve().parents[2] / "cmake/modules/RootBuildOptions.cmake"
    print(r"""\page cmake_options CMake build options

Set a boolean option with `-Dname=ON` or `-Dname=OFF` when configuring %ROOT.
For example, `cmake -S . -B build -Dtesting=ON` enables testing.
Defaults depend on the platform and build configuration. Run
`cmake -LAH -N build` to inspect the cached settings in your build directory.

Option | Description
------ | -----------""")
    for name, description in sorted(read_options(source.read_text(encoding="utf-8"))):
        print(f"`{name}` | {escape(description, quote=False)}")
