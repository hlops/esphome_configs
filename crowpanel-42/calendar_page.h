#pragma once

#include <cctype>
#include <cstring>
#include <string>
#include <vector>

struct CalendarEvent {
  std::string time;
  std::string user;
  std::string room;
  std::string text;
};

inline std::string calendar_trim(const std::string &s) {
  size_t start = 0;
  size_t end = s.size();
  while (start < end && std::isspace(static_cast<unsigned char>(s[start])))
    start++;
  while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1])))
    end--;
  return s.substr(start, end - start);
}

inline bool calendar_is_key_at(const std::string &s, size_t pos, const char *key) {
  const size_t key_len = std::strlen(key);
  if (s.compare(pos, key_len, key) != 0)
    return false;
  if (pos > 0) {
    const unsigned char prev = static_cast<unsigned char>(s[pos - 1]);
    if (std::isalnum(prev) || prev == '_')
      return false;
  }
  size_t p = pos + key_len;
  if (p < s.size() && (s[p] == '\'' || s[p] == '"'))
    p++;
  while (p < s.size() && (s[p] == ' ' || s[p] == '\t'))
    p++;
  return p < s.size() && s[p] == ':';
}

// Supports YAML-like, JSON and Python-dict representations of formatted_events.
inline std::vector<CalendarEvent> parse_calendar_events(const std::string &raw, const std::string &wanted_user) {
  static const char *const keys[4] = {"time", "user", "room", "text"};
  std::vector<CalendarEvent> events;
  CalendarEvent current;
  bool has_current = false;
  size_t cursor = 0;

  while (cursor < raw.size()) {
    size_t best_pos = std::string::npos;
    int best_field = -1;

    for (int field = 0; field < 4; field++) {
      size_t search = cursor;
      while (search < raw.size()) {
        size_t pos = raw.find(keys[field], search);
        if (pos == std::string::npos)
          break;
        if (calendar_is_key_at(raw, pos, keys[field])) {
          if (best_pos == std::string::npos || pos < best_pos) {
            best_pos = pos;
            best_field = field;
          }
          break;
        }
        search = pos + 1;
      }
    }

    if (best_pos == std::string::npos)
      break;

    size_t colon = raw.find(':', best_pos);
    if (colon == std::string::npos)
      break;

    size_t p = colon + 1;
    while (p < raw.size() && (raw[p] == ' ' || raw[p] == '\t'))
      p++;

    std::string value;
    if (p < raw.size() && (raw[p] == '\'' || raw[p] == '"')) {
      const char quote = raw[p++];
      while (p < raw.size()) {
        char c = raw[p++];
        if (c == '\\' && p < raw.size()) {
          char next = raw[p++];
          if (next == 'n')
            value += '\n';
          else
            value += next;
        } else if (c == quote) {
          break;
        } else {
          value += c;
        }
      }
    } else {
      size_t start = p;
      while (p < raw.size() && raw[p] != ',' && raw[p] != '}' && raw[p] != ']' && raw[p] != '\n' && raw[p] != '\r')
        p++;
      value = calendar_trim(raw.substr(start, p - start));
    }

    if (best_field == 0) {
      if (has_current) {
        if (current.user == wanted_user)
          events.push_back(current);
        current = CalendarEvent{};
      }
      current.time = value;
      has_current = true;
    } else if (best_field == 1) {
      current.user = value;
    } else if (best_field == 2) {
      current.room = value;
    } else if (best_field == 3) {
      current.text = value;
    }

    cursor = p > best_pos ? p : best_pos + 1;
  }

  if (has_current && current.user == wanted_user)
    events.push_back(current);

  return events;
}

// Draws the shared calendar page layout for the selected user.
template<typename Display, typename Font, typename Color>
inline void draw_calendar_page(Display &it, Font *title_font, Font *small_font, Font *body_font, Color color,
                               const std::string &header, const std::string &raw_events,
                               const std::string &user, const char *page_label) {
  it.fill(color);
  it.printf(20, 14, title_font, color, "%s", header.c_str());
  it.print(335, 20, small_font, color, page_label);
  it.line(20, 52, 380, 52, color);

  auto events = parse_calendar_events(raw_events, user);
  if (events.empty()) {
    it.print(20, 68, body_font, color, "- Событий нет.");
    return;
  }

  int y = 68;
  for (const auto &ev : events) {
    if (y > 270)
      break;
    it.printf(20, y, body_font, color, "%s  %s  %s", ev.time.c_str(), ev.room.c_str(), ev.text.c_str());
    y += 32;
  }
}
