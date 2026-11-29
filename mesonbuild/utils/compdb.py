# SPDX-License-Identifier: Apache-2.0
# Copyright 2026 WHP contributors

from __future__ import annotations

import json
import os
from pathlib import Path
import tempfile


def publish_compdb(destination: Path, data: bytes) -> None:
    """Validate Ninja's JSON and publish it without truncating an older database."""
    records = json.loads(data)
    if not isinstance(records, list):
        raise ValueError('Compilation database must be a JSON array')
    for index, record in enumerate(records):
        if not isinstance(record, dict) or not all(
                isinstance(record.get(key), str) for key in ('directory', 'file', 'command')):
            raise ValueError(f'Invalid Ninja compilation database entry {index}')
    del records

    temporary = None
    try:
        with tempfile.NamedTemporaryFile(mode='wb', dir=destination.parent,
                                         prefix='.compile_commands-', delete=False) as output:
            temporary = Path(output.name)
            output.write(data)
        os.replace(temporary, destination)
    finally:
        if temporary is not None:
            temporary.unlink(missing_ok=True)
