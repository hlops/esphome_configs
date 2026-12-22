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
    {"ничего", 0, 1, 100000u, static_cast<uint8_t>(7)},
    {"тут ничего нет", 0, 50, 1u, static_cast<uint8_t>(7)},
    {"ничего нету", 0, 50, 1u, static_cast<uint8_t>(7)},
    {"пусто", 0, 50, 1u, static_cast<uint8_t>(7)},
    {"здесь так пусто...", 0, 50, 1u, static_cast<uint8_t>(7)},
    {"как же здесь пусто!", 0, 50, 1u, static_cast<uint8_t>(7)},
    {"все еще ничего", 3, 50, 1u, static_cast<uint8_t>(7)},
    {"по-прежнему - ничего", 3, 50, 1u, static_cast<uint8_t>(7)},
    {"совершенно ничего здесь нет", 3, 50, 1u, static_cast<uint8_t>(7)},
    {"не-а...", 3, 50, 1u, static_cast<uint8_t>(7)},
    {"решительно ничего", 5, 50, 1u, static_cast<uint8_t>(7)},
    {"абсолютно ничего", 5, 50, 1u, static_cast<uint8_t>(7)},
    {"пусто и все тут", 5, 50, 1u, static_cast<uint8_t>(7)},
    {"ровным счетом ничего", 5, 50, 1u, static_cast<uint8_t>(7)},
    {"уютное такое, ламповое ничего", 5, 50, 1u, static_cast<uint8_t>(7)},
    {"кстати, вы уже нажали кнопку ${count} раз", 5, 50, 1u, static_cast<uint8_t>(4)},
    {"кстати, вы уже нажали кнопку ${count} раза", 5, 50, 1u, static_cast<uint8_t>(2)},
    {"тут ничего нет, но вы держитесь", 10, 50, 1u, static_cast<uint8_t>(7)},
    {"вы точно читаете надписи на кнопках?", 10, 50, 1u, static_cast<uint8_t>(7)},
    {"чуда снова не произошло, но попытка засчитана", 10, 50, 1u, static_cast<uint8_t>(7)},
    {"пусто, как в степи, где ветер разговаривает сам с собой", 15, 50, 1u, static_cast<uint8_t>(7)},
    {"признайтесь, вам не надоело?", 15, 50, 1u, static_cast<uint8_t>(7)},
    {"на что вы надеетесь?", 15, 50, 1u, static_cast<uint8_t>(7)},
    {"ладно, продолжайте, мне приятно...", 15, 50, 1u, static_cast<uint8_t>(7)},
    {"я конечно не считаю, но вы уже нажали кнопку ${count} раз", 15, 50, 1u, static_cast<uint8_t>(4)},
    {"я конечно не считаю, но вы уже нажали кнопку ${count} раза", 15, 50, 1u, static_cast<uint8_t>(2)},
    {"и зачем вы так давите?", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"а вы упорный!", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"нет, правда... на что вы надеетесь?", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"может хватит?", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"вы серьезно думали, что с ${count}-го раза что-то изменится", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"спойлер: на следующем нажатии тоже ничего не будет", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"а вдруг в этот раз?.. нет, показалось", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"в этой кнопке меньше смысла, чем в инструкции к зубочистке", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"вы ведь понимаете, что кнопка называется «ничего» не просто так?", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"попробуйте нажать еще раз, вдруг реальность сломается?", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"ваш энтузиазм слегка пугает", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"кажется, у вас слишком много свободного времени", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"кажется, это начало прекрасной бессмысленной традиции", 20, 50, 1u, static_cast<uint8_t>(7)},
    {"совершеннейшая пустота", 20, 60, 1u, static_cast<uint8_t>(7)},
    {"палец не устал?", 30, 50, 1u, static_cast<uint8_t>(7)},
    {"не жалко себя - пожалейте кнопку!", 30, 50, 1u, static_cast<uint8_t>(7)},
    {"ваше упорство достойно лучшего применения!", 30, 50, 1u, static_cast<uint8_t>(7)},
    {"перестаньте мне тыкать!", 30, 50, 1u, static_cast<uint8_t>(7)},
    {"вы не устали?", 30, 50, 1u, static_cast<uint8_t>(7)},
    {"давайте, ломайте!", 30, 50, 1u, static_cast<uint8_t>(7)},
    {"путь в тысячу кликов начинается с одного бессмысленного нажатия", 40, 100, 1u, static_cast<uint8_t>(7)},
    {"познай пустоту", 40, 100, 1u, static_cast<uint8_t>(7)},
    {"не всякое действие ведет к цели, некоторые просто тренируют смирение", 50, 80, 1u, static_cast<uint8_t>(7)},
    {"даже в самой глубокой пустоте иногда прячется пустота поменьше. но здесь нет и ее", 50, 100, 1u, static_cast<uint8_t>(7)},
    {"мудрый не ищет смысла там, где его не клали", 50, 100, 1u, static_cast<uint8_t>(7)},
    {"нажав на «ничего», ты познал истинную природу пустоты", 50, 100, 1u, static_cast<uint8_t>(7)},
    {"постигший «ничего» перестает нажимать. ты, видимо, еще в начале пути", 60, 80, 1u, static_cast<uint8_t>(7)},
    {"ты смотришь в пустоту, пустота смотрит в тебя, и оба не понимаете зачем", 60, 100, 1u, static_cast<uint8_t>(7)},
    {"истинное учение не нуждается в результате", 60, 100, 1u, static_cast<uint8_t>(7)},
    {"суть вещей – это пустота, но в этой пустоте больше, чем ты можешь себе представить", 70, 100, 1u, static_cast<uint8_t>(7)},
    {"имей терпение или оно поимеет тебя", 70, 100, 1u, static_cast<uint8_t>(7)},
    {"если очень долго таращиться в пустоту, можно что-то увидеть", 80, 100, 1u, static_cast<uint8_t>(7)},
    {"когда ты познал Пустоту, все остальное становится незначительным", 100, 2147483647, 1u, static_cast<uint8_t>(7)},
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
