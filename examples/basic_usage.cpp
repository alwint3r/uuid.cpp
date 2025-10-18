#include <iostream>
#include <string_view>

#include "uuid/uuid.hpp"

namespace {

std::string_view to_string(uuid::variant v) {
  switch (v) {
  case uuid::variant::ncs:
    return "NCS";
  case uuid::variant::rfc4122:
    return "RFC4122";
  case uuid::variant::microsoft:
    return "Microsoft";
  case uuid::variant::future:
    return "Future";
  }
  return "Unknown";
}

std::string_view to_string(uuid::version v) {
  switch (v) {
  case uuid::version::time_based:
    return "v1 (time-based)";
  case uuid::version::dce_security:
    return "v2 (DCE security)";
  case uuid::version::name_md5:
    return "v3 (name-based md5)";
  case uuid::version::random:
    return "v4 (random)";
  case uuid::version::name_sha1:
    return "v5 (name-based sha1)";
  case uuid::version::unknown:
  default:
    return "unknown";
  }
}

} // namespace

int main() {
  uuid::generator generator;

  const auto id = generator();
  std::cout << "Generated UUID: " << id << '\n';

  const auto id2 = uuid::uuid::v4();
  std::cout << "Generated UUID too: " << id2 << '\n';

  const auto as_string = id.to_string();
  const auto parsed = uuid::uuid::from_string(as_string);
  if (!parsed) {
    std::cerr << "Parsing failed unexpectedly\n";
    return 1;
  }

  std::cout << "Variant: " << to_string(parsed->detect_variant()) << '\n';
  std::cout << "Version: " << to_string(parsed->detect_version()) << '\n';

  return 0;
}
