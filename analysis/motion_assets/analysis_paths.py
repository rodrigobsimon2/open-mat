"""Load sibling analysis scripts as modules (they are not a package)."""

import importlib.util
from pathlib import Path
from types import ModuleType

HERE = Path(__file__).resolve().parent


def load_end_positions_module() -> ModuleType:
    """Return analysis/motion_assets/motion_end_positions.py as a module."""
    spec = importlib.util.spec_from_file_location(
        "motion_end_positions", HERE / "motion_end_positions.py"
    )
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module
