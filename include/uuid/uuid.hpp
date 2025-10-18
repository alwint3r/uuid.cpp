#pragma once

#include <algorithm>
#include <array>
#include <chrono>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <ostream>
#include <random>
#include <stdexcept>
#include <string>
#include <string_view>

namespace uuid {

enum class variant { ncs, rfc4122, microsoft, future };

enum class version {
  unknown = 0,
  time_based = 1,
  dce_security = 2,
  name_md5 = 3,
  random = 4,
  name_sha1 = 5,
  reordered_time = 6,
  unix_time = 7,
  custom = 8
};

class uuid {
public:
  using value_type = std::array<std::uint8_t, 16>;

  static constexpr std::size_t size() noexcept { return value_type{}.size(); }

  constexpr uuid() = default;

  static uuid v4();

  static uuid v7();

  static std::optional<uuid> from_string(std::string_view str) noexcept;

  static uuid from_string_or_throw(std::string_view str);

  static constexpr uuid nil() noexcept { return uuid{}; }

  static constexpr uuid from_bytes(value_type bytes) noexcept {
    return uuid(bytes);
  }

  [[nodiscard]] std::string to_string() const;

  [[nodiscard]] constexpr const value_type &bytes() const noexcept {
    return bytes_;
  }

  [[nodiscard]] constexpr const std::uint8_t *data() const noexcept {
    return bytes_.data();
  }

  [[nodiscard]] constexpr bool is_nil() const noexcept;

  [[nodiscard]] constexpr variant detect_variant() const noexcept;

  [[nodiscard]] constexpr version detect_version() const noexcept;

  friend bool operator==(const uuid &, const uuid &) = default;
  friend auto operator<=>(const uuid &, const uuid &) = default;

private:
  explicit constexpr uuid(value_type bytes) : bytes_(bytes) {}

  value_type bytes_{};
};

namespace detail {

inline int hex_to_int(char c) noexcept {
  if (c >= '0' && c <= '9') {
    return c - '0';
  }
  if (c >= 'a' && c <= 'f') {
    return c - 'a' + 10;
  }
  if (c >= 'A' && c <= 'F') {
    return c - 'A' + 10;
  }
  return -1;
}

inline std::mt19937_64 make_engine() {
  std::random_device rd;
  std::seed_seq seq{rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd()};
  return std::mt19937_64{seq};
}

inline std::mt19937_64 &global_engine() {
  thread_local auto engine = make_engine();
  return engine;
}

template <typename Engine>
inline uuid::value_type generate_v4_bytes(Engine &engine) {
  std::uniform_int_distribution<int> dist(0, 255);
  uuid::value_type bytes{};
  for (auto &b : bytes) {
    b = static_cast<std::uint8_t>(dist(engine));
  }
  bytes[6] = static_cast<std::uint8_t>((bytes[6] & 0x0F) | 0x40);
  bytes[8] = static_cast<std::uint8_t>((bytes[8] & 0x3F) | 0x80);
  return bytes;
}

} // namespace detail

inline uuid uuid::v4() {
  auto &engine = detail::global_engine();
  return from_bytes(detail::generate_v4_bytes(engine));
}

inline uuid uuid::v7() {
  using namespace std::chrono;

  const auto now = time_point_cast<milliseconds>(system_clock::now());
  auto timestamp = static_cast<std::uint64_t>(now.time_since_epoch().count());

  value_type bytes{};
  for (int i = 5; i >= 0; --i) {
    bytes[static_cast<std::size_t>(i)] =
        static_cast<std::uint8_t>(timestamp & 0xFFu);
    timestamp >>= 8;
  }

  auto &engine = detail::global_engine();
  std::uniform_int_distribution<std::uint16_t> dist12(0, 0x0FFF);
  const auto rand_a = dist12(engine);

  bytes[6] = static_cast<std::uint8_t>(0x70 | ((rand_a >> 8) & 0x0Fu));
  bytes[7] = static_cast<std::uint8_t>(rand_a & 0xFFu);

  std::uniform_int_distribution<int> byte_dist(0, 255);
  for (std::size_t i = 8; i < bytes.size(); ++i) {
    bytes[i] = static_cast<std::uint8_t>(byte_dist(engine));
  }

  bytes[8] = static_cast<std::uint8_t>((bytes[8] & 0x3Fu) | 0x80u);

  return from_bytes(bytes);
}

inline std::optional<uuid> uuid::from_string(std::string_view str) noexcept {
  std::array<std::uint8_t, 32> nibbles{};
  std::size_t nibble_count = 0;
  for (char c : str) {
    if (c == '-' || c == '{' || c == '}') {
      continue;
    }
    const int value = detail::hex_to_int(c);
    if (value < 0 || nibble_count >= nibbles.size()) {
      return std::nullopt;
    }
    nibbles[nibble_count++] = static_cast<std::uint8_t>(value);
  }

  if (nibble_count != nibbles.size()) {
    return std::nullopt;
  }

  value_type bytes{};
  for (std::size_t i = 0; i < bytes.size(); ++i) {
    const auto high = static_cast<std::uint8_t>(nibbles[2 * i] << 4);
    const auto low = nibbles[2 * i + 1];
    bytes[i] = static_cast<std::uint8_t>(high | low);
  }

  return from_bytes(bytes);
}

inline uuid uuid::from_string_or_throw(std::string_view str) {
  if (auto parsed = from_string(str)) {
    return *parsed;
  }
  throw std::invalid_argument(
      "uuid::from_string_or_throw: invalid UUID representation");
}

inline std::string uuid::to_string() const {
  static constexpr char hex_digits[] = "0123456789abcdef";
  std::string result;
  result.reserve(36);
  for (std::size_t i = 0; i < bytes_.size(); ++i) {
    if (i == 4 || i == 6 || i == 8 || i == 10) {
      result.push_back('-');
    }
    const auto byte = bytes_[i];
    result.push_back(hex_digits[(byte >> 4) & 0x0F]);
    result.push_back(hex_digits[byte & 0x0F]);
  }
  return result;
}

inline constexpr bool uuid::is_nil() const noexcept {
  for (auto byte : bytes_) {
    if (byte != 0) {
      return false;
    }
  }
  return true;
}

inline constexpr variant uuid::detect_variant() const noexcept {
  const auto octet = bytes_[8];
  if ((octet & 0x80u) == 0x00u) {
    return variant::ncs;
  }
  if ((octet & 0xC0u) == 0x80u) {
    return variant::rfc4122;
  }
  if ((octet & 0xE0u) == 0xC0u) {
    return variant::microsoft;
  }
  return variant::future;
}

inline constexpr version uuid::detect_version() const noexcept {
  const auto nibble = static_cast<std::uint8_t>((bytes_[6] >> 4) & 0x0F);
  switch (nibble) {
  case 1:
    return version::time_based;
  case 2:
    return version::dce_security;
  case 3:
    return version::name_md5;
  case 4:
    return version::random;
  case 5:
    return version::name_sha1;
  case 6:
    return version::reordered_time;
  case 7:
    return version::unix_time;
  case 8:
    return version::custom;
  default:
    return version::unknown;
  }
}

class generator {
public:
  generator() : engine_(detail::make_engine()) {}

  explicit generator(std::uint64_t seed) : engine_(seed) {}

  uuid operator()() {
    return uuid::from_bytes(detail::generate_v4_bytes(engine_));
  }

private:
  std::mt19937_64 engine_;
};

inline std::ostream &operator<<(std::ostream &os, const uuid &value) {
  return os << value.to_string();
}

} // namespace uuid

namespace std {

template <> struct hash<uuid::uuid> {
  std::size_t operator()(const uuid::uuid &value) const noexcept {
    const auto &data = value.bytes();
    std::size_t hash = 1469598103934665603ull;
    for (auto byte : data) {
      hash ^= static_cast<std::size_t>(byte);
      hash *= 1099511628211ull;
    }
#if SIZE_MAX < 0xFFFFFFFFFFFFFFFFull
    hash ^= hash >> 32;
#endif
    return hash;
  }
};

} // namespace std
