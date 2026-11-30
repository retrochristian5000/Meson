# SPDX-License-Identifier: Apache-2.0
# Copyright 2026 WHP contributors

from __future__ import annotations

import json
import os
from pathlib import Path
import tempfile
import subprocess
from typing import BinaryIO


def _validate_records(records: object) -> None:
    if not isinstance(records, list):
        raise ValueError('Compilation database must be a JSON array')
    for index, record in enumerate(records):
        if not isinstance(record, dict) or not all(
                isinstance(record.get(key), str) for key in ('directory', 'file', 'command')):
            raise ValueError(f'Invalid Ninja compilation database entry {index}')


def _publish_compdb(destination: Path, write) -> None:
    temporary = None
    try:
        with tempfile.NamedTemporaryFile(mode='wb', dir=destination.parent,
                                         prefix='.compile_commands-', delete=False) as output:
            temporary = Path(output.name)
            write(output)
        with temporary.open('rb') as source:
            _validate_records(json.load(source))
        os.replace(temporary, destination)
    finally:
        if temporary is not None:
            temporary.unlink(missing_ok=True)


def publish_compdb(destination: Path, data: bytes) -> None:
    """Validate Ninja's JSON and publish it without truncating an older database."""
    _publish_compdb(destination, lambda output: output.write(data))


def generate_compdb(destination: Path, command: list[str], cwd: str) -> None:
    """Spool Ninja output to disk before validating and publishing it."""
    def write(output: BinaryIO) -> None:
        subprocess.run(command, cwd=cwd, stdout=output, check=True)

    _publish_compdb(destination, write)
