# SPDX-License-Identifier: Apache-2.0
# Copyright 2021 The Meson development team

from __future__ import annotations


import importlib.resources
from pathlib import PurePosixPath, Path
import typing as T

if T.TYPE_CHECKING:
    from .environment import Environment

class DataFile:
    def __init__(self, path: str) -> None:
        self.path = PurePosixPath(path)

    def write_once(self, path: Path) -> None:
        if not path.exists():
            resource = importlib.resources.files('mesonbuild').joinpath(self.path.as_posix())
            path.write_text(resource.read_text(encoding='utf-8'), encoding='utf-8')

    def write_to_private(self, env: 'Environment') -> Path:
        resource = importlib.resources.files('mesonbuild').joinpath(self.path.as_posix())
        if isinstance(resource, Path):
            return resource

        out_file = Path(env.scratch_dir) / 'data' / self.path.name
        out_file.parent.mkdir(exist_ok=True)
        self.write_once(out_file)
        return out_file
