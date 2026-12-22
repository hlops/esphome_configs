#!/usr/bin/env python3
"""Сгенерировать quotes.h из quotes.json.

Запускать после изменения JSON:
    python3 crowpanel-579/generate_quotes.py
"""

from __future__ import annotations

import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
SOURCE = HERE / "quotes.json"
TARGET = HERE / "quotes.h"


def cpp_string(value: str) -> str:
    return '"' + value.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n") + '"'


def main() -> None:
    raw = json.loads(SOURCE.read_text(encoding="utf-8"))
    if not isinstance(raw, list) or not raw:
        raise SystemExit("quotes.json must be a non-empty JSON array")

    quotes = []
    for index, item in enumerate(raw):
        if not isinstance(item, dict):
            raise SystemExit(f"quote #{index}: must be an object")
        fields = []
        for key in ("quote", "author", "source"):
            value = item.get(key)
            if not isinstance(value, str):
                raise SystemExit(f"quote #{index}: {key} must be a string")
            if not value.strip():
                raise SystemExit(f"quote #{index}: {key} must not be empty")
            fields.append(cpp_string(value))
        quotes.append(fields)

    lines = [
        "#pragma once",
        "",
        "#include <cstddef>",
        "",
        "// Сгенерировано из crowpanel-579/quotes.json",
        "// Не редактируйте вручную: измените JSON и запустите",
        "// python3 crowpanel-579/generate_quotes.py",
        "struct QuoteData {",
        "  const char *quote;",
        "  const char *author;",
        "  const char *source;",
        "};",
        "",
        "static const QuoteData QUOTES[] = {",
    ]
    for quote, author, source in quotes:
        lines.append(f"    {{{quote}, {author}, {source}}},")
    lines += [
        "};",
        "",
        "static const size_t QUOTE_COUNT = sizeof(QUOTES) / sizeof(QUOTES[0]);",
        "",
    ]
    TARGET.write_text("\n".join(lines), encoding="utf-8")
    print(f"Wrote {TARGET} ({len(quotes)} quotes)")


if __name__ == "__main__":
    main()
