from pathlib import Path

HEADER = """/*
 * Macropadxc
 * Copyright (C) 2026 Macropadxc contributors
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

"""

TARGET_DIRS = [
    Path("Client/client"),
    Path("Client/service"),
    Path("Firmware/src"),
    Path("Firmware/include"),
]
EXTENSIONS = {".c", ".cpp", ".h", ".hpp"}
DRY_RUN = False

for folder in TARGET_DIRS:
    if not folder.exists():
        continue
    for path in sorted(folder.rglob("*")):
        if not path.is_file() or path.suffix.lower() not in EXTENSIONS:
            continue
        with path.open("r", encoding="utf-8-sig", newline="") as f:
            text = f.read()
        head = text[:600]
        if "Copyright (C)" in head or "SPDX-License-Identifier" in head:
            print(f"[skip] {path}")
            continue
        print(f"[add]  {path}")
        if not DRY_RUN:
            eol = "\r\n" if "\r\n" in text else "\n"
            formatted_header = HEADER.replace("\n", eol)
            with path.open("w", encoding="utf-8", newline="") as f:
                f.write(formatted_header + text)