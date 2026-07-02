"""Check the local Python environment for the thesis experiments."""

from __future__ import annotations

import importlib.util
import platform
import sys


REQUIRED_MODULES = [
    "numpy",
    "pandas",
    "matplotlib",
    "scipy",
]

OPTIONAL_MODULES = [
    "streamlit",
    "flask",
]


def module_available(name: str) -> bool:
    return importlib.util.find_spec(name) is not None


def main() -> int:
    print(f"Python: {sys.version.split()[0]}")
    print(f"Executable: {sys.executable}")
    print(f"Platform: {platform.platform()}")
    print()

    missing_required = []
    print("Required modules:")
    for name in REQUIRED_MODULES:
        available = module_available(name)
        print(f"  {name}: {'OK' if available else 'MISSING'}")
        if not available:
            missing_required.append(name)

    print()
    print("Optional modules:")
    for name in OPTIONAL_MODULES:
        available = module_available(name)
        print(f"  {name}: {'OK' if available else 'MISSING'}")

    if missing_required:
        print()
        print("Missing required modules: " + ", ".join(missing_required))
        return 1

    return 0


if __name__ == "__main__":
    raise SystemExit(main())

