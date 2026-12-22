#pragma once

// Сгенерировано из crowpanel-579/nothing_messages.json
// Не редактируйте вручную: измените JSON и запустите
// python3 crowpanel-579/generate_nothing_messages.py

#include <cstddef>
#include <cstdint>
#include <string>
#include "esphome/core/helpers.h"

enum NothingPlural : uint8_t {
  NOTHING_PLURAL_ONE = 1 << 0,
  NOTHING_PLURAL_FEW = 1 << 1,
  NOTHING_PLURAL_MANY = 1 << 2,
  NOTHING_PLURAL_ANY = NOTHING_PLURAL_ONE | NOTHING_PLURAL_FEW | NOTHING_PLURAL_MANY,
};

struct NothingMessage {
  const char *text;
  int min_count;
  int max_count;
  uint32_t weight;
  uint8_t plural_mask;
};

static const NothingMessage NOTHING_MESSAGES[] = {
    {"тут ничего нет", 0, 2147483647, 2u, static_cast<uint8_t>(7)},
    {"все еще ничего", 3, 2147483647, 1u, static_cast<uint8_t>(7)},
    {"совершенно ничего", 3, 2147483647, 2u, static_cast<uint8_t>(7)},
    {"не-а...", 3, 2147483647, 1u, static_cast<uint8_t>(7)},
    {"зачем вы нажимаете?", 5, 2147483647, 1u, static_cast<uint8_t>(7)},
    {"вам не надоело?", 5, 2147483647, 1u, static_cast<uint8_t>(7)},
    {"продолжайте, мне приятно...", 10, 2147483647, 1u, static_cast<uint8_t>(7)},
    {"а у вас молоко убежало...", 10, 2147483647, 1u, static_cast<uint8_t>(7)},
    {"а вы упорный!", 20, 2147483647, 1u, static_cast<uint8_t>(7)},
    {"нет, правда... на что вы надеетесь?", 20, 2147483647, 1u, static_cast<uint8_t>(7)},
    {"палец не устал?", 30, 2147483647, 1u, static_cast<uint8_t>(7)},
    {"не жалко себя - пожалейте кнопку", 30, 2147483647, 1u, static_cast<uint8_t>(7)},
    {"все еще ничего нет...", 2, 2147483647, 1u, static_cast<uint8_t>(7)},
    {"вы уже нажали кнопку ${count} раз", 5, 2147483647, 1u, static_cast<uint8_t>(4)},
    {"вы уже нажали кнопку ${count} раза", 5, 2147483647, 1u, static_cast<uint8_t>(2)},
    {"я конечно не считаю, но вы уже нажали кнопку ${count} раз", 20, 2147483647, 1u, static_cast<uint8_t>(4)},
    {"я конечно не считаю, но вы уже нажали кнопку ${count} раза", 20, 2147483647, 1u, static_cast<uint8_t>(2)},
};

static const size_t NOTHING_MESSAGE_COUNT =
    sizeof(NOTHING_MESSAGES) / sizeof(NOTHING_MESSAGES[0]);

inline NothingPlural nothing_plural_for(int count) {
  if (count < 0)
    count = -count;
  const int n10 = count % 10;
  const int n100 = count % 100;
  if (n10 == 1 && n100 != 11)
    return NOTHING_PLURAL_ONE;
  if (n10 >= 2 && n10 <= 4 && (n100 < 12 || n100 > 14))
    return NOTHING_PLURAL_FEW;
  return NOTHING_PLURAL_MANY;
}

inline bool nothing_message_matches(const NothingMessage &message, int count) {
  if (count < message.min_count || count > message.max_count)
    return false;
  return (message.plural_mask &
          static_cast<uint8_t>(nothing_plural_for(count))) != 0;
}

inline const NothingMessage *pick_nothing_message(int count) {
  uint32_t total_weight = 0;
  for (size_t i = 0; i < NOTHING_MESSAGE_COUNT; i++) {
    if (nothing_message_matches(NOTHING_MESSAGES[i], count))
      total_weight += NOTHING_MESSAGES[i].weight;
  }
  if (total_weight == 0)
    return nullptr;

  uint32_t choice = esphome::random_uint32() % total_weight;
  for (size_t i = 0; i < NOTHING_MESSAGE_COUNT; i++) {
    if (!nothing_message_matches(NOTHING_MESSAGES[i], count))
      continue;
    if (choice < NOTHING_MESSAGES[i].weight)
      return &NOTHING_MESSAGES[i];
    choice -= NOTHING_MESSAGES[i].weight;
  }
  return nullptr;
}

inline std::string render_nothing_message(const NothingMessage &message, int count) {
  std::string result = message.text;
  const std::string token = "${count}";
  const std::string value = std::to_string(count);
  size_t pos = 0;
  while ((pos = result.find(token, pos)) != std::string::npos) {
    result.replace(pos, token.size(), value);
    pos += value.size();
  }
  return result;
}
