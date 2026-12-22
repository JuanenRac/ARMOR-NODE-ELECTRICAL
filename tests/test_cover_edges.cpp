// ARMOR-NODE-ELECTRICAL - host tests of the edges of the meters at work and of the switches: the lines that are not in use, the names of values that no rule produces, a command whose
// every field is wrong in turn, a switch that is refused, a token of the wrong size and a source of random bytes that fails. Stand-ins only; no real contactor or meter was used.
// Copyright (C) 2026 JuanenRac (Electro Hobby 3D) <electrohobby3d@gmail.com>. GPL-3.0-or-later.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <string>
#include <string_view>

#include "../core/hmac_sha256.hpp"
#include "../core/json.hpp"
#include "../core/meter_runner.hpp"
#include "../core/netplan.hpp"
#include "../core/switch_set.hpp"

static int failures = 0;
static int checks = 0;
#define CHECK(condition)                                                              \
  do {                                                                                \
    ++checks;                                                                         \
    if (!(condition)) {                                                               \
      ++failures;                                                                     \
      std::printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #condition);                \
    }                                                                                 \
  } while (0)

using namespace armor;
namespace pzem = armor::electrical::pzem;
namespace el = armor::electrical;

static config::Settings settings_with(std::initializer_list<config::MeterSetting> meters) {
  config::Settings s = config::default_settings("a1b2c3");
  std::size_t i = 0;
  for (const config::MeterSetting& m : meters) s.meters[i++] = m;
  return s;
}

static void test_lines_in_use() {
  // only a meter on the second line: the node has a meter, the first line has none and the second one is in use
  config::MeterSetting second;
  second.enabled = true; second.channel = "inverter"; second.address = 3; second.line = 2;
  manager::Runner runner(settings_with({second}));
  CHECK(runner.any_meter() && !runner.line_in_use(0) && runner.line_in_use(1));
  CHECK(!runner.line_in_use(-1) && !runner.line_in_use(2) && !runner.line_in_use(100));
  CHECK(runner.bus(0).state == "disabled" && runner.bus(1).state == "starting");
  // opening or failing a line that has no meter changes nothing
  runner.set_line_open(0);
  runner.set_line_failed("no pins", 0);
  runner.set_line_open(-1);
  runner.set_line_failed("no line", 7);
  CHECK(runner.bus(0).state == "disabled" && runner.bus(0).error.empty());
  // the second line opens and then fails with its reason
  runner.set_line_open(1);
  CHECK(runner.bus(1).state == "running");
  runner.set_line_failed("uart busy", 1);
  CHECK(runner.bus(1).state == "error" && runner.bus(1).error == "uart busy");
  // any value of line other than 1 selects the first status
  CHECK(&runner.bus(5) == &runner.bus(0) && &runner.bus(-3) == &runner.bus(0) && &runner.bus(1) != &runner.bus(0));
  // and the first line alone
  config::MeterSetting first;
  first.enabled = true; first.channel = "grid"; first.address = 1; first.line = 1;
  manager::Runner one(settings_with({first}));
  CHECK(one.any_meter() && one.line_in_use(0) && !one.line_in_use(1));
  one.set_line_failed("no uart", 0);
  CHECK(one.bus(0).state == "error" && one.bus(0).error == "no uart");
  // a meter with a line number out of range falls back to the first line
  config::MeterSetting odd = first;
  odd.line = 9;
  manager::Runner fallback(settings_with({odd}));
  CHECK(fallback.line_in_use(0) && !fallback.line_in_use(1) && fallback.meters()[0].line == 1);
}

static void test_result_text() {
  CHECK(std::string(manager::result_text(static_cast<pzem::Result>(99))) == "?");
  CHECK(std::string(manager::result_text(pzem::Result::kOk)).empty());
  CHECK(std::string(manager::result_text(pzem::Result::kTooShort)) == "silent" && std::string(manager::result_text(pzem::Result::kCrc)) == "crc");
  CHECK(std::string(manager::result_text(pzem::Result::kAddress)) == "address" && std::string(manager::result_text(pzem::Result::kException)) == "exception");
  CHECK(std::string(manager::result_text(pzem::Result::kFunction)) == "function" && std::string(manager::result_text(pzem::Result::kLength)) == "length");
  CHECK(std::string(manager::result_text(pzem::Result::kRange)) == "range");
  CHECK(std::string(manager::result_text(static_cast<pzem::Result>(8))) == "?");  // the first value past the last one named
  CHECK(std::string(armor::netplan::to_text(static_cast<armor::netplan::Layout>(99))) == "wifi-station");
}

// The keyed hash at the edge of the block size, and the lowercase hexadecimal reader with every kind of bad text.
static void test_hash_edges() {
  using armor::hash::from_hex;
  using armor::hash::hmac_sha256;
  using armor::hash::sha256;
  using armor::hash::to_hex;
  CHECK(to_hex(sha256("")) == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
  CHECK(to_hex(sha256("abc")) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
  // RFC 4231, case 1: a short key
  const std::uint8_t short_key[20] = {0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b};
  CHECK(to_hex(hmac_sha256(short_key, sizeof short_key, "Hi There")) == "b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7");
  // RFC 4231, cases 6 and 7: a key longer than the block is hashed first
  const std::string long_key(131, static_cast<char>(0xaa));
  const std::uint8_t* long_bytes = reinterpret_cast<const std::uint8_t*>(long_key.data());
  CHECK(to_hex(hmac_sha256(long_bytes, long_key.size(), "Test Using Larger Than Block-Size Key - Hash Key First")) ==
        "60e431591ee0b67f0d8a26aacbf5b77f8e0bc6213728c5140546040f0ee37f54");
  CHECK(to_hex(hmac_sha256(long_bytes, long_key.size(),
                           "This is a test using a larger than block-size key and a larger than block-size data. The key needs to be hashed before being used by the HMAC algorithm.")) ==
        "9b09ffa71b942fcb27635fbcd5b0e944bfdc63644f0713938a7f51535c3a35e2");
  // an empty key and an empty message still give a digest
  CHECK(to_hex(hmac_sha256(nullptr, 0, "")) == "b613679a0814d9ec772f95d778c35fc5ff1697c493715653c6c712144292c5ad");
  // exactly one block of key is used as it is; one byte more is hashed first and so equals the hashed key used as a key
  const std::string block_key(64, 'k'), over_key(65, 'k');
  const std::uint8_t* block_bytes = reinterpret_cast<const std::uint8_t*>(block_key.data());
  const std::uint8_t* over_bytes = reinterpret_cast<const std::uint8_t*>(over_key.data());
  const armor::hash::Digest block_hashed = sha256(block_key), over_hashed = sha256(over_key);
  CHECK(hmac_sha256(over_bytes, over_key.size(), "m") == hmac_sha256(over_hashed.data(), over_hashed.size(), "m"));
  CHECK(hmac_sha256(block_bytes, block_key.size(), "m") != hmac_sha256(block_hashed.data(), block_hashed.size(), "m"));
  CHECK(hmac_sha256(block_bytes, block_key.size(), "m") != hmac_sha256(over_bytes, over_key.size(), "m"));
  // the hexadecimal reader: an odd length, a capital letter, a stray character and a half pair are all refused; an empty text is an empty answer
  std::string out = "left over";
  CHECK(from_hex("", out) && out.empty());
  CHECK(from_hex("00ff7f", out) && out.size() == 3 && static_cast<unsigned char>(out[1]) == 0xff && out[2] == 0x7f);
  CHECK(!from_hex("abc", out) && !from_hex("A0", out) && !from_hex("0A", out) && !from_hex("0g", out) && !from_hex("g0", out) && !from_hex("0 ", out));
  CHECK(!from_hex(std::string_view("0\0", 2), out) && !from_hex("0:", out) && !from_hex("0`", out));
  CHECK(from_hex("09af", out) && out.size() == 2 && static_cast<unsigned char>(out[1]) == 0xaf);
}

// The JSON reader and writer where the text is cut, wrong or not what the caller asked for.
static void test_json_edges() {
  json::Value v;
  // every short escape and a character of two, three and four bytes
  CHECK(json::parse("\"a\\\"\\\\\\/\\b\\f\\n\\r\\t\"", v) && v.is_string() && v.text == std::string("a\"\\/\b\f\n\r\t"));
  CHECK(json::parse("\"\\u00e9\"", v) && v.text == "\xc3\xa9");
  CHECK(json::parse("\"\\u20ac\"", v) && v.text == "\xe2\x82\xac");
  CHECK(json::parse("\"\\ud83d\\ude00\"", v) && v.text == "\xf0\x9f\x98\x80");
  // bad escapes: an unknown letter, a short or non hexadecimal code, a lone half of a surrogate pair, a pair whose second half is not a low surrogate, and a text cut in the middle
  CHECK(!json::parse("\"\\x\"", v) && !json::parse("\"\\u12\"", v) && !json::parse("\"\\u12zz\"", v));
  CHECK(!json::parse("\"\\ud83d\"", v) && !json::parse("\"\\ud83dx\"", v) && !json::parse("\"\\ud83d\\u0041\"", v) && !json::parse("\"\\ude00\"", v));
  CHECK(!json::parse("\"abc", v) && !json::parse("\"abc\\", v) && !json::parse("\"\\ud83d\\", v) && !json::parse("", v) && !json::parse("   ", v));
  // the writer's quoting: control characters become a code, the delete character and bytes past 127 are kept
  CHECK(json::quote("") == "\"\"");
  CHECK(json::quote(std::string("a\x01\x1f", 3)) == "\"a\\u0001\\u001f\"");
  CHECK(json::quote("\"\\\n\r\t") == "\"\\\"\\\\\\n\\r\\t\"");
  CHECK(json::quote("\x7f\xc3\xa9") == "\"\x7f\xc3\xa9\"");
  CHECK(json::quote(std::string("a\0b", 3)) == "\"a\\u0000b\"");
  // the typed readers: a member of the wrong kind, a value that is not an object, a whole number at each end of its range, one past it, a fraction, not-a-number and infinity
  CHECK(json::parse("{\"n\":5,\"s\":\"x\",\"b\":true,\"f\":2.5,\"big\":1e300}", v));
  CHECK(v.integer_or("n", -1, 5, 5) == 5 && v.integer_or("n", -1, 6, 9) == -1 && v.integer_or("n", -1, 1, 4) == -1 && v.integer_or("n", -1, 0, 5) == 5);
  CHECK(v.integer_or("f", -1, 0, 10) == -1 && v.integer_or("s", -1, 0, 10) == -1 && v.integer_or("b", -1, 0, 10) == -1 && v.integer_or("none", -1, 0, 10) == -1);
  CHECK(v.integer_or("big", -1, 0, 10) == -1);
  CHECK(v.number_or("s", 7.0) == 7.0 && v.number_or("b", 7.0) == 7.0 && v.number_or("none", 7.0) == 7.0 && v.number_or("f", 7.0) == 2.5);
  CHECK(v.bool_or("n", false) == false && v.bool_or("s", true) == true && v.bool_or("b", false) == true && v.bool_or("none", true) == true);
  CHECK(v.string_or("n", "fb") == "fb" && v.string_or("none", "fb") == "fb" && v.string_or("s", "fb") == "x");
  json::Value odd;
  odd.type = json::Type::kObject;
  odd.names = {"nan", "inf", "ninf"};
  json::Value nan_value, inf_value, ninf_value;
  nan_value.type = inf_value.type = ninf_value.type = json::Type::kNumber;
  nan_value.number = std::nan("");
  inf_value.number = std::numeric_limits<double>::infinity();
  ninf_value.number = -std::numeric_limits<double>::infinity();
  odd.items = {nan_value, inf_value, ninf_value};
  CHECK(odd.integer_or("nan", -1, -100, 100) == -1 && odd.integer_or("inf", -1, -100, 100) == -1 && odd.integer_or("ninf", -1, -100, 100) == -1);
  CHECK(odd.integer_or("inf", -1, std::numeric_limits<long long>::min(), std::numeric_limits<long long>::max()) == -1);
  json::Value list;
  CHECK(json::parse("[1,2]", list) && list.get("a") == nullptr && list.integer_or("a", 9, 0, 10) == 9 && list.string_or("a", "fb") == "fb" && !list.bool_or("a", false));
  json::Value scalar;
  CHECK(json::parse("3", scalar) && scalar.get("a") == nullptr && scalar.number_or("a", 1.5) == 1.5);
  // numbers cut or badly written, and one past what a double holds (read as infinity, so no whole number comes out of it)
  CHECK(!json::parse("-", v) && !json::parse("1.", v) && !json::parse("1e", v) && !json::parse("1e+", v) && !json::parse("01", v) && !json::parse("1 2", v));
  CHECK(json::parse("-0", v) && v.is_number() && v.number == 0.0);
  CHECK(json::parse("{\"huge\":1e999}", v) && !std::isfinite(v.number_or("huge", 0.0)) && v.integer_or("huge", -1, 0, 10) == -1);
  // a repeated name is refused whole
  CHECK(!json::parse("{\"a\":1,\"a\":2}", v));
}

static void test_names() {
  CHECK(std::string(el::action_name(static_cast<el::Action>(99))) == "arm");
  CHECK(std::string(el::answer_name(static_cast<el::Answer>(99))) == "not_supported");
  CHECK(std::string(el::fault_name(static_cast<el::Fault>(99))) == "none");
  CHECK(std::string(el::fault_name(el::Fault::kDisabled)) == "disabled" && std::string(el::fault_name(el::Fault::kBothClosed)) == "both_closed");
  CHECK(std::string(el::side_name(el::Source::kNone)) == "none" && std::string(el::side_name(el::Source::kB)) == "b");
  CHECK(el::command_topic("") .empty() && el::result_topic("").empty() && el::command_topic("Bad Id").empty() && el::result_topic("has space").empty());
  CHECK(el::command_topic("electrical-1") == "armor/electrical/electrical-1/command" && el::result_topic("electrical-1") == "armor/electrical/electrical-1/result");
  CHECK(!el::command_topic(std::string(65, 'a')).empty() == false);
}

static void test_ids_and_tokens() {
  CHECK(el::valid_command_id("c0ffee0123456789") && !el::valid_command_id("C0FFEE0123456789") && !el::valid_command_id("c0ffee012345678") && !el::valid_command_id("c0ffee01234567890") &&
        !el::valid_command_id("c0ffee012345678g"));
  CHECK(el::valid_code("abcdefgh") && el::valid_code("a1b2c3d4e5f6a7b8c9d0e1f2a3b4c5d6") && !el::valid_code("abcdefg") && !el::valid_code("a1b2c3d4e5f6a7b8c9d0e1f2a3b4c5d6e") &&
        !el::valid_code("ABCDEFGH") && !el::valid_code("abcdefg-") && !el::valid_code("abcd efgh"));
}

static std::string cmd(const std::string& body) { return "{\"kind\":\"electrical_command\",\"node_id\":\"electrical-1\"," + body + "}"; }
static const char* kOk = "\"timestamp_ms\":1,\"command_id\":\"c0ffee0123456789\",\"switch\":\"transfer\",\"action\":\"open\"";

static void test_parse_edges() {
  el::SwitchCommand out;
  std::string why;
  CHECK(el::parse_command(cmd(kOk), out, &why) && out.action == el::Action::kOpen && out.token.empty());
  CHECK(el::parse_command(cmd(kOk), out));   // no reason asked for
  CHECK(!el::parse_command("[]", out, &why) && why == "not a JSON object");
  CHECK(!el::parse_command("{", out, &why) && why == "not a JSON object");
  CHECK(!el::parse_command(cmd(std::string(kOk) + ",\"extra\":1"), out, &why) && why == "a field that is not in the contract");
  CHECK(!el::parse_command("{\"node_id\":\"electrical-1\"," + std::string(kOk) + "}", out, &why) && why == "kind");
  CHECK(!el::parse_command("{\"kind\":5,\"node_id\":\"electrical-1\"," + std::string(kOk) + "}", out, &why) && why == "kind");
  CHECK(!el::parse_command("{\"kind\":\"other\",\"node_id\":\"electrical-1\"," + std::string(kOk) + "}", out, &why) && why == "kind");
  CHECK(!el::parse_command("{\"kind\":\"electrical_command\"," + std::string(kOk) + "}", out, &why) && why == "node_id");
  CHECK(!el::parse_command("{\"kind\":\"electrical_command\",\"node_id\":3," + std::string(kOk) + "}", out, &why) && why == "node_id");
  CHECK(!el::parse_command("{\"kind\":\"electrical_command\",\"node_id\":\"Bad Node\"," + std::string(kOk) + "}", out, &why) && why == "node_id");
  const char* stamps[] = {"-1", "1.5", "9007199254740992", "\"1\"", "null", "true", "1e300"};
  for (const char* stamp : stamps) {
    CHECK(!el::parse_command(cmd(std::string("\"timestamp_ms\":") + stamp + ",\"command_id\":\"c0ffee0123456789\",\"switch\":\"transfer\",\"action\":\"open\""), out, &why) && why == "timestamp_ms");
  }
  CHECK(!el::parse_command(cmd("\"command_id\":\"c0ffee0123456789\",\"switch\":\"transfer\",\"action\":\"open\""), out, &why) && why == "timestamp_ms");
  CHECK(el::parse_command(cmd("\"timestamp_ms\":0,\"command_id\":\"c0ffee0123456789\",\"switch\":\"transfer\",\"action\":\"open\""), out));
  CHECK(!el::parse_command(cmd("\"timestamp_ms\":1,\"switch\":\"transfer\",\"action\":\"open\""), out, &why) && why == "command_id");
  CHECK(!el::parse_command(cmd("\"timestamp_ms\":1,\"command_id\":7,\"switch\":\"transfer\",\"action\":\"open\""), out, &why) && why == "command_id");
  CHECK(!el::parse_command(cmd("\"timestamp_ms\":1,\"command_id\":\"short\",\"switch\":\"transfer\",\"action\":\"open\""), out, &why) && why == "command_id");
  CHECK(!el::parse_command(cmd("\"timestamp_ms\":1,\"command_id\":\"c0ffee0123456789\",\"action\":\"open\""), out, &why) && why == "switch");
  CHECK(!el::parse_command(cmd("\"timestamp_ms\":1,\"command_id\":\"c0ffee0123456789\",\"switch\":4,\"action\":\"open\""), out, &why) && why == "switch");
  CHECK(!el::parse_command(cmd("\"timestamp_ms\":1,\"command_id\":\"c0ffee0123456789\",\"switch\":\"Bad Switch\",\"action\":\"open\""), out, &why) && why == "switch");
  CHECK(!el::parse_command(cmd("\"timestamp_ms\":1,\"command_id\":\"c0ffee0123456789\",\"switch\":\"transfer\""), out, &why) && why == "action");
  CHECK(!el::parse_command(cmd("\"timestamp_ms\":1,\"command_id\":\"c0ffee0123456789\",\"switch\":\"transfer\",\"action\":9"), out, &why) && why == "action");
  CHECK(!el::parse_command(cmd("\"timestamp_ms\":1,\"command_id\":\"c0ffee0123456789\",\"switch\":\"transfer\",\"action\":\"explode\""), out, &why) && why == "action");
  // every action of the contract
  const char* kinds[] = {"arm", "close_a", "close_b", "open", "acknowledge"};
  const el::Action actions[] = {el::Action::kArm, el::Action::kCloseA, el::Action::kCloseB, el::Action::kOpen, el::Action::kAcknowledge};
  for (int i = 0; i < 5; ++i) {
    const bool closes = i == 1 || i == 2;
    const std::string with_token = std::string(",\"token\":\"abcdefgh12345678\"");
    const std::string body = std::string("\"timestamp_ms\":1,\"command_id\":\"c0ffee0123456789\",\"switch\":\"transfer\",\"action\":\"") + kinds[i] + "\"";
    CHECK(el::parse_command(cmd(body + (closes ? with_token : "")), out) && out.action == actions[i] && out.token.empty() != closes);
    CHECK(!el::parse_command(cmd(body + (closes ? "" : with_token)), out, &why) && why == "a token goes on close_a and close_b and on nothing else");
  }
  // a token that is not a string, or not made of the right characters
  const std::string close = "\"timestamp_ms\":1,\"command_id\":\"c0ffee0123456789\",\"switch\":\"transfer\",\"action\":\"close_a\"";
  CHECK(!el::parse_command(cmd(close + ",\"token\":12345678"), out, &why) && why == "token");
  CHECK(!el::parse_command(cmd(close + ",\"token\":\"ABCDEFGH\""), out, &why) && why == "token");
  CHECK(!el::parse_command(cmd(close + ",\"token\":\"abc\""), out, &why) && why == "token");
}

static void test_result_json() {
  el::SwitchCommand command;
  command.node_id = "electrical-1"; command.command_id = "c0ffee0123456789"; command.switch_id = "transfer"; command.action = el::Action::kArm;
  const std::string with_token = el::result_json("electrical-1", 5, command, el::Answer::kNone, "0123456789abcdef");
  CHECK(with_token.find("\"token\":\"0123456789abcdef\"") != std::string::npos && with_token.find("\"accepted\":true") != std::string::npos);
  const std::string without = el::result_json("electrical-1", 5, command, el::Answer::kNone);
  CHECK(without.find("token") == std::string::npos && without.find("\"refusal\":\"none\"") != std::string::npos);
  const std::string refused = el::result_json("electrical-1", 5, command, el::Answer::kFault, "0123456789abcdef");
  CHECK(refused.find("token") == std::string::npos && refused.find("\"accepted\":false") != std::string::npos && refused.find("\"refusal\":\"fault\"") != std::string::npos);
  command.action = el::Action::kCloseA;
  CHECK(el::result_json("electrical-1", 5, command, el::Answer::kNone, "0123456789abcdef").find("token") == std::string::npos);
}

static el::SwitchConfig config_for(const std::string& id, bool allowed = true) {
  el::SwitchConfig c;
  c.id = id; c.label = "Transfer"; c.source_a = "grid"; c.source_b = "inverter";
  c.transfer = el::TransferConfig{allowed, 2000, 1000, 10'000};
  return c;
}

static void test_add_edges() {
  el::SwitchSet set("electrical-1", [](std::uint8_t* out, std::size_t n) { for (std::size_t i = 0; i < n; ++i) out[i] = static_cast<std::uint8_t>(i * 29 + 3); return true; });
  CHECK(set.size() == 0 && !set.switching_enabled() && set.switches_json(0).empty());
  CHECK(!set.add(config_for("Bad Id")) && !set.add(config_for("")) && set.size() == 0);
  el::SwitchConfig long_label = config_for("one");
  long_label.label = std::string(41, 'x');
  CHECK(!set.add(long_label));
  long_label.label = std::string(40, 'x');
  CHECK(set.add(long_label) && set.size() == 1);
  el::SwitchConfig bad_a = config_for("two"), bad_b = config_for("three"), empty_sources = config_for("four", false);
  bad_a.source_a = "Not Valid"; bad_b.source_b = "Not Valid";
  empty_sources.source_a.clear(); empty_sources.source_b.clear(); empty_sources.label.clear();
  CHECK(!set.add(bad_a) && !set.add(bad_b) && set.add(empty_sources) && set.size() == 2);
  CHECK(!set.add(config_for("one")));          // repeated
  CHECK(set.add(config_for("five")) && set.add(config_for("six")) && set.size() == el::SwitchSet::kMaxSwitches);
  CHECK(!set.add(config_for("seven")));        // a fifth
  // the message of a switch with neither label nor sources leaves those fields out
  const std::string json = set.switches_json(0);
  CHECK(json.find("\"id\":\"four\"") != std::string::npos);
  // an unknown switch: nothing to read, nothing energised, nothing to set
  set.set_feedback("nowhere", el::Feedback{true, true});
  CHECK(!set.coils("nowhere").a && !set.coils("nowhere").b && set.fault("nowhere") == el::Fault::kNone && set.selected("nowhere") == el::Source::kNone);
  CHECK(set.switching_enabled());
}

static void test_switching_off_only() {
  el::SwitchSet set("electrical-1", [](std::uint8_t* out, std::size_t n) { for (std::size_t i = 0; i < n; ++i) out[i] = 1; return true; });
  CHECK(set.add(config_for("only", false)) && !set.switching_enabled());
}

static void test_handle_edges() {
  std::uint8_t counter = 0;
  bool random_works = true;
  el::SwitchSet set("electrical-1", [&](std::uint8_t* out, std::size_t n) { if (!random_works) return false; for (std::size_t i = 0; i < n; ++i) out[i] = static_cast<std::uint8_t>(counter++ * 41 + 7); return true; });
  set.add(config_for("transfer"));
  set.add(config_for("off", false));
  auto command = [](const std::string& action, const std::string& target, const std::string& token = "", const std::string& node = "electrical-1") {
    return "{\"kind\":\"electrical_command\",\"node_id\":\"" + node + "\",\"timestamp_ms\":1,\"command_id\":\"c0ffee0123456789\",\"switch\":\"" + target + "\",\"action\":\"" + action + "\"" +
           (token.empty() ? "" : ",\"token\":\"" + token + "\"") + "}";
  };
  auto refusal = [&](const std::string& text, std::uint64_t now) {
    const std::string answer = set.handle(text, now);
    armor::json::Value v;
    if (answer.empty() || !armor::json::parse(answer, v)) return std::string("<none>");
    return v.string_or("refusal", "<missing>");
  };
  CHECK(set.handle("not json", 0).empty() && set.handle(command("open", "transfer", "", "other-node"), 0).empty());
  CHECK(refusal(command("open", "nowhere"), 0) == "unknown_switch");
  CHECK(refusal(command("arm", "off"), 0) == "disabled" && refusal(command("acknowledge", "off"), 0) == "disabled" && refusal(command("open", "off"), 0) == "none");
  CHECK(refusal(command("close_a", "transfer", "abcdefgh12345678"), 0) == "not_armed");
  // a random source that fails: no arm is granted
  random_works = false;
  CHECK(refusal(command("arm", "transfer"), 10) == "not_supported");
  random_works = true;
  // an arm gives a token; a token of another size is a wrong token and disarms
  std::string answer = set.handle(command("arm", "transfer"), 20);
  armor::json::Value v;
  CHECK(armor::json::parse(answer, v) && v.bool_or("accepted", false));
  const std::string token = v.string_or("token", "");
  CHECK(token.size() == 16);
  CHECK(refusal(command("close_a", "transfer", "abcdefgh"), 30) == "bad_token");
  CHECK(refusal(command("close_a", "transfer", token), 40) == "not_armed");   // the wrong token spent the arm
  // a token that differs in one character only
  answer = set.handle(command("arm", "transfer"), 50);
  armor::json::parse(answer, v);
  std::string near = v.string_or("token", "");
  near[15] = near[15] == 'a' ? 'b' : 'a';
  CHECK(refusal(command("close_b", "transfer", near), 60) == "bad_token");
  // the token runs out with the arm window
  answer = set.handle(command("arm", "transfer"), 100);
  armor::json::parse(answer, v);
  const std::string late = v.string_or("token", "");
  set.tick(100 + 10'001);
  CHECK(refusal(command("close_a", "transfer", late), 100 + 10'002) == "not_armed");
  // a good token closes b; the request is accepted and the controller wants b
  answer = set.handle(command("arm", "transfer"), 20'000);
  armor::json::parse(answer, v);
  const std::string good = v.string_or("token", "");
  CHECK(refusal(command("close_b", "transfer", good), 20'010) == "none");
  CHECK(refusal(command("close_b", "transfer", good), 20'020) == "not_armed");   // spent
  // acknowledge with nothing latched
  const std::string ack = refusal(command("acknowledge", "transfer"), 20'030);
  CHECK(ack == "none" || ack == "not_confirmed_open");
  set.tick(20'040);
  const std::string json = set.switches_json(20'040);
  CHECK(json.find("\"id\":\"transfer\"") != std::string::npos && json.find("\"id\":\"off\"") != std::string::npos);
}

int main() {
  test_lines_in_use();
  test_result_text();
  test_hash_edges();
  test_json_edges();
  test_names();
  test_ids_and_tokens();
  test_parse_edges();
  test_result_json();
  test_add_edges();
  test_switching_off_only();
  test_handle_edges();
  std::printf("%d checks, %d failures\n", checks, failures);
  return failures == 0 ? 0 : 1;
}
