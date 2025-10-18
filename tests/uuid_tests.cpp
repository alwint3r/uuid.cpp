#include <iostream>
#include <string_view>

#include "uuid/uuid.hpp"

namespace {

int failures = 0;

void expect(bool condition, std::string_view message) {
  if (!condition) {
    ++failures;
    std::cerr << "Test failure: " << message << '\n';
  }
}

void roundtrip_check(const uuid::uuid &id) {
  const auto as_string = id.to_string();
  const auto parsed = uuid::uuid::from_string(as_string);
  expect(parsed.has_value(), "Roundtrip parsing should succeed");
  if (parsed) {
    expect(parsed->bytes() == id.bytes(), "Parsed UUID bytes mismatch");
  }
}

void test_v4_generation() {
  const auto id = uuid::uuid::v4();
  expect(!id.is_nil(), "v4 UUID should not be nil");
  expect(id.detect_variant() == uuid::variant::rfc4122,
         "v4 UUID should use RFC4122 variant");
  expect(id.detect_version() == uuid::version::random,
         "v4 UUID should report version 4");
  roundtrip_check(id);
}

void test_v7_generation() {
  const auto id = uuid::uuid::v7();
  expect(id.detect_variant() == uuid::variant::rfc4122,
         "v7 UUID should use RFC4122 variant");
  expect(id.detect_version() == uuid::version::unix_time,
         "v7 UUID should report version 7");
  roundtrip_check(id);
}

void test_nil_uuid() {
  const auto nil = uuid::uuid::nil();
  expect(nil.is_nil(), "Nil UUID should report nil");
  expect(nil.detect_version() == uuid::version::unknown,
         "Nil UUID should report unknown version");
  expect(nil.detect_variant() == uuid::variant::ncs,
         "Nil UUID should report NCS variant");
}

void test_from_string_invalid() {
  expect(!uuid::uuid::from_string("not-a-uuid").has_value(),
         "Invalid literal should fail to parse");
  expect(!uuid::uuid::from_string("00000000-0000-0000-0000-00000000000")
              .has_value(),
         "Truncated literal should fail to parse");
  expect(!uuid::uuid::from_string("").has_value(),
         "Empty literal should fail to parse");
}

} // namespace

int main() {
  test_v4_generation();
  test_v7_generation();
  test_nil_uuid();
  test_from_string_invalid();

  if (failures == 0) {
    std::cout << "All uuid tests passed\n";
    return 0;
  }

  std::cerr << failures << " test(s) failed\n";
  return 1;
}
