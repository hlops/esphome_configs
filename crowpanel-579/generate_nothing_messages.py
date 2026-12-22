#!/usr/bin/env python3
"""Сгенерировать nothing_messages.h из nothing_messages.json.

Запускать после изменения JSON:
    python3 crowpanel-579/generate_nothing_messages.py
"""

from __future__ import annotations

import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
SOURCE = HERE / "nothing_messages.json"
TARGET = HERE / "nothing_messages.h"

PLURAL_BITS = {
    "one": 1 << 0,
    "few": 1 << 1,
    "many": 1 << 2,
}
PLURAL_ANY = sum(PLURAL_BITS.values())


def cpp_string(value: str) -> str:
    return '"' + value.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n") + '"'


def plural_mask(value: object) -> int:
    if value is None:
        return PLURAL_ANY
    values = value if isinstance(value, list) else [value]
    mask = 0
    for item in values:
        key = str(item).strip().lower()
        if key in ("any", "all", ""):
            mask |= PLURAL_ANY
        elif key in PLURAL_BITS:
            mask |= PLURAL_BITS[key]
        else:
            raise ValueError(f"unknown plural value: {item!r}")
    return mask or PLURAL_ANY


def main() -> None:
    raw = json.loads(SOURCE.read_text(encoding="utf-8"))
    if not isinstance(raw, list) or not raw:
        raise SystemExit("nothing_messages.json must be a non-empty JSON array")

    messages = []
    for index, item in enumerate(raw):
        if not isinstance(item, dict) or not isinstance(item.get("text"), str):
            raise SystemExit(f"message #{index}: text must be a string")
        text = item["text"]
        if not text:
            raise SystemExit(f"message #{index}: text must not be empty")

        minimum = item.get("min_count", item.get("min", 0))
        maximum = item.get("max_count", item.get("max", 2147483647))
        weight = item.get("weight", 1)
        if not isinstance(minimum, int) or not isinstance(maximum, int):
            raise SystemExit(f"message #{index}: min/max must be integers")
        if minimum > maximum:
            raise SystemExit(f"message #{index}: min_count is greater than max_count")
        if not isinstance(weight, int) or weight <= 0:
            raise SystemExit(f"message #{index}: weight must be a positive integer")

        messages.append(
            (
                cpp_string(text),
                minimum,
                maximum,
                weight,
                plural_mask(item.get("plural")),
            )
        )

    lines = [
        "#pragma once",
        "",
        "// Сгенерировано из crowpanel-579/nothing_messages.json",
        "// Не редактируйте вручную: измените JSON и запустите",
        "// python3 crowpanel-579/generate_nothing_messages.py",
        "",
        "#include <cstddef>",
        "#include <cstdint>",
        "#include <string>",
        '#include "esphome/core/helpers.h"',
        "",
        "enum NothingPlural : uint8_t {",
        "  NOTHING_PLURAL_ONE = 1 << 0,",
        "  NOTHING_PLURAL_FEW = 1 << 1,",
        "  NOTHING_PLURAL_MANY = 1 << 2,",
        "  NOTHING_PLURAL_ANY = NOTHING_PLURAL_ONE | NOTHING_PLURAL_FEW | NOTHING_PLURAL_MANY,",
        "};",
        "",
        "struct NothingMessage {",
        "  const char *text;",
        "  int min_count;",
        "  int max_count;",
        "  uint32_t weight;",
        "  uint8_t plural_mask;",
        "};",
        "",
        "static const NothingMessage NOTHING_MESSAGES[] = {",
    ]
    for text, minimum, maximum, weight, mask in messages:
        lines.append(
            f"    {{{text}, {minimum}, {maximum}, {weight}u, "
            f"static_cast<uint8_t>({mask})}},"
        )
    lines += [
        "};",
        "",
        "static const size_t NOTHING_MESSAGE_COUNT =",
        "    sizeof(NOTHING_MESSAGES) / sizeof(NOTHING_MESSAGES[0]);",
        "",
        "inline NothingPlural nothing_plural_for(int count) {",
        "  if (count < 0)",
        "    count = -count;",
        "  const int n10 = count % 10;",
        "  const int n100 = count % 100;",
        "  if (n10 == 1 && n100 != 11)",
        "    return NOTHING_PLURAL_ONE;",
        "  if (n10 >= 2 && n10 <= 4 && (n100 < 12 || n100 > 14))",
        "    return NOTHING_PLURAL_FEW;",
        "  return NOTHING_PLURAL_MANY;",
        "}",
        "",
        "inline bool nothing_message_matches(const NothingMessage &message, int count) {",
        "  if (count < message.min_count || count > message.max_count)",
        "    return false;",
        "  return (message.plural_mask &",
        "          static_cast<uint8_t>(nothing_plural_for(count))) != 0;",
        "}",
        "",
        "inline const NothingMessage *pick_nothing_message(int count) {",
        "  uint32_t total_weight = 0;",
        "  for (size_t i = 0; i < NOTHING_MESSAGE_COUNT; i++) {",
        "    if (nothing_message_matches(NOTHING_MESSAGES[i], count))",
        "      total_weight += NOTHING_MESSAGES[i].weight;",
        "  }",
        "  if (total_weight == 0)",
        "    return nullptr;",
        "",
        "  uint32_t choice = esphome::random_uint32() % total_weight;",
        "  for (size_t i = 0; i < NOTHING_MESSAGE_COUNT; i++) {",
        "    if (!nothing_message_matches(NOTHING_MESSAGES[i], count))",
        "      continue;",
        "    if (choice < NOTHING_MESSAGES[i].weight)",
        "      return &NOTHING_MESSAGES[i];",
        "    choice -= NOTHING_MESSAGES[i].weight;",
        "  }",
        "  return nullptr;",
        "}",
        "",
        "inline std::string render_nothing_message(const NothingMessage &message, int count) {",
        '  std::string result = message.text;',
        '  const std::string token = "${count}";',
        "  const std::string value = std::to_string(count);",
        "  size_t pos = 0;",
        "  while ((pos = result.find(token, pos)) != std::string::npos) {",
        "    result.replace(pos, token.size(), value);",
        "    pos += value.size();",
        "  }",
        "  return result;",
        "}",
        "",
    ]
    TARGET.write_text("\n".join(lines), encoding="utf-8")
    print(f"Wrote {TARGET} ({len(messages)} messages)")


if __name__ == "__main__":
    main()
