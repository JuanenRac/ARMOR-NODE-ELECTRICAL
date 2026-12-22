// ARMOR-NODE-ELECTRICAL - host tests of the exact limits and the failures of the small rules around the relays and the analog inputs: the names and topics a relay accepts, how long the broker may
// be out of reach, the numbers an analog channel is held to, and what the relay bank does at the edge of its slots and with a partner that is not there.
// Copyright (C) 2026 JuanenRac (Electro Hobby 3D) <electrohobby3d@gmail.com>. GPL-3.0-or-later.
// No relay, ADC or broker is used: every value is written out in the test, so a run is the same every time.
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "../core/analog.hpp"
#include "../core/electrical_config.hpp"
#include "../core/relay_bank.hpp"
#include "../core/relay_remote.hpp"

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

// ---- the names and topics of a relay ----------------------------------------------------------------------------------------------------------

static void test_relay_names_and_topics() {
  // A relay's name is 1 to 32 characters of lowercase letters, digits, - and _, and does not begin with - or _.
  CHECK(config::valid_device_name(std::string(32, 'a')) && !config::valid_device_name(std::string(33, 'a')) && !config::valid_device_name(""));
  CHECK(!config::valid_device_name("-pump") && !config::valid_device_name("_pump") && config::valid_device_name("p-ump_1") && config::valid_device_name("0"));
  for (const char* bad : {"Pump", "pu mp", "pu/mp", "pu+mp", "pu#mp", "pump\n", "pümp"}) CHECK(!config::valid_device_name(bad));

  // The topic is built only for a valid node and relay, and only for the three words the node uses.
  CHECK(relays::topic("electrical-1", std::string(32, 'a'), "set") == "armor/device/electrical-1/" + std::string(32, 'a') + "/set");
  CHECK(relays::topic("electrical-1", std::string(33, 'a'), "set").empty());
  CHECK(relays::topic("", "lights", "set").empty() && relays::topic("Electrical-1", "lights", "set").empty() && relays::topic("electrical-1", "lights", "").empty());
  CHECK(relays::topic("electrical-1", "lights", "SET").empty() && relays::topic("electrical-1", "lights", "set/").empty());
  CHECK(relays::command_filter("").empty() && relays::command_filter("-bad").empty() && relays::command_filter("a") == "armor/device/a/+/set");

  // A command topic gives back the relay's name only when it is exactly node, relay, "set".
  const std::string node = "electrical-1";
  CHECK(relays::relay_of_command_topic(node, "armor/device/electrical-1/a/set") == "a");
  CHECK(relays::relay_of_command_topic(node, "armor/device/electrical-1/" + std::string(32, 'a') + "/set") == std::string(32, 'a'));
  CHECK(relays::relay_of_command_topic(node, "armor/device/electrical-1/" + std::string(33, 'a') + "/set").empty());
  for (const char* other : {"armor/device/electrical-1/set", "armor/device/electrical-1//set", "armor/device/electrical-1/-a/set", "armor/device/electrical-1/a/set/", "armor/device/electrical-1/a/b/set",
                            "armor/device/electrical-10/a/set", "armor/device/electrical-1/A/set", "armor/device/electrical-1/a/state", "/armor/device/electrical-1/a/set", "armor/device/electrical-1/"})
    CHECK(relays::relay_of_command_topic(node, other).empty());
  CHECK(relays::relay_of_command_topic("Bad Node", "armor/device/Bad Node/a/set").empty());

  // The words of a command: spaces and case around it are ignored, nothing else is added.
  CHECK(relays::parse_command("  \tON\r\n") == relays::Action::kOn && relays::parse_command("tRuE") == relays::Action::kOn && relays::parse_command("  ") == relays::Action::kNone);
  CHECK(relays::parse_command("01") == relays::Action::kNone && relays::parse_command("-1") == relays::Action::kNone && relays::parse_command("o n") == relays::Action::kNone);
}

// ---- the broker out of reach ------------------------------------------------------------------------------------------------------------------

static void test_link_watch_edges() {
  relays::LinkWatch watch;
  CHECK(!watch.lost() && watch.lost_for_ms(5000) == 0);
  // The time counts from the first moment it was lost, whatever follows while it is still down.
  watch.update(false, 1000);
  watch.update(false, 4000);
  CHECK(watch.lost() && watch.lost_for_ms(1000) == 0 && watch.lost_for_ms(4000) == 3000);
  // Coming back clears it at once; losing it again starts a new count.
  watch.update(true, 5000);
  CHECK(!watch.lost() && watch.lost_for_ms(9000) == 0);
  watch.update(false, 9000);
  CHECK(watch.lost_for_ms(9500) == 500);
  // An "up" with no loss before it changes nothing.
  relays::LinkWatch quiet;
  quiet.update(true, 100);
  CHECK(!quiet.lost());

  // The relay opens exactly when the wait is reached; 0 and a negative wait mean never; the largest wait does not overflow.
  CHECK(!relays::must_open(1, 999) && relays::must_open(1, 1000) && relays::must_open(1, 1001));
  CHECK(!relays::must_open(0, 1ULL << 40) && !relays::must_open(-1, 1ULL << 40) && !relays::must_open(-86400, 0));
  CHECK(!relays::must_open(86400, 86399999ULL) && relays::must_open(86400, 86400000ULL));
  CHECK(!relays::must_open(2147483647, 2147483646000ULL) && relays::must_open(2147483647, 2147483647000ULL));
}

// ---- the analog channel -----------------------------------------------------------------------------------------------------------------------

static config::AnalogSetting analog_input(const char* quantity, double nominal_voltage_v = 0.0) {
  config::AnalogSetting a;
  a.enabled = true; a.channel = "x"; a.pin = 1; a.quantity = quantity; a.mode = "dc"; a.nominal_voltage_v = nominal_voltage_v;
  return a;
}

static void test_analog_channel_limits() {
  analog::Energy energy;
  electrical::AnalogChannel out;
  // A voltage is never negative and never above what the message allows, and the edges themselves go through.
  const config::AnalogSetting volts = analog_input("voltage");
  analog::fill_channel(volts, -0.001, 0, energy, out);
  CHECK(out.has_voltage && !out.has_current && out.voltage_v == 0.0);
  analog::fill_channel(volts, 1000.0, 0, energy, out);
  CHECK(out.voltage_v == 1000.0);
  analog::fill_channel(volts, 1000.5, 0, energy, out);
  CHECK(out.voltage_v == 1000.0);
  // A current is held to plus or minus 1000 A; without a nominal voltage there is no power and no energy.
  const config::AnalogSetting amps = analog_input("current");
  analog::fill_channel(amps, -1000.5, 0, energy, out);
  CHECK(out.has_current && out.current_a == -1000.0 && !out.has_power && !out.has_energy);
  analog::fill_channel(amps, 1000.5, 0, energy, out);
  CHECK(out.current_a == 1000.0);
  // With a nominal voltage, the power is the current times it, held to a million watts, and says it is estimated.
  const config::AnalogSetting mains = analog_input("current", 230.0);
  analog::fill_channel(mains, 2.0, 0, energy, out);
  CHECK(out.has_power && out.power_estimated && out.power_w == 460.0 && out.has_energy);
  analog::fill_channel(mains, 1000.0, 0, energy, out);
  CHECK(out.power_w == 230000.0);
  const config::AnalogSetting big = analog_input("current", 100000.0);
  analog::fill_channel(big, 1000.0, 0, energy, out);
  CHECK(out.power_w == 1000000.0);
  analog::fill_channel(big, -1000.0, 0, energy, out);
  CHECK(out.power_w == -1000000.0);

  // The energy only grows: a negative power and a zero time add nothing, and a long time at a power adds exactly power times time.
  analog::Energy only_up;
  only_up.add(-500.0, 3600000);
  only_up.add(0.0, 3600000);
  only_up.add(500.0, 0);
  CHECK(only_up.kwh() == 0.0);
  only_up.add(1000.0, 3600000);
  CHECK(only_up.kwh() > 0.999999 && only_up.kwh() < 1.000001);
  only_up.add(-1000.0, 3600000);
  CHECK(only_up.kwh() > 0.999999 && only_up.kwh() < 1.000001);

  // The energy in the channel is the node's total up to now, and it is held under the ceiling of the message.
  analog::Energy total;
  electrical::AnalogChannel first, second;
  analog::fill_channel(mains, 10.0, 3600000, total, first);
  analog::fill_channel(mains, 10.0, 3600000, total, second);
  CHECK(second.energy_kwh > first.energy_kwh && first.energy_kwh > 2.29 && first.energy_kwh < 2.31);
  analog::Energy huge;
  huge.add(1.0e12, 3600000ULL * 1000);
  analog::fill_channel(mains, 1.0, 0, huge, out);
  CHECK(out.energy_kwh == 10000000.0);

  // No samples is no reading: the channel is not produced and the energy is not touched.
  analog::Energy untouched;
  electrical::AnalogChannel none;
  CHECK(!analog::make_channel(mains, std::vector<double>{}, 1000, untouched, none) && untouched.kwh() == 0.0);
  CHECK(analog::make_channel(volts, std::vector<double>{1650.0}, 0, untouched, none) && none.voltage_v == 1.65);
  adcstream::Measurement invalid;
  CHECK(!analog::make_channel_measured(volts, invalid, 0, untouched, none));
}

static void test_analog_quantity_edges() {
  config::AnalogSetting a = analog_input("voltage");
  a.zero_below = 0.5;
  // A value under the limit is zero; the limit itself and a negative value of the same size are kept (the test is on the size, and strictly under).
  CHECK(analog::quantity_of(a, {499.0}) == 0.0 && analog::quantity_of(a, {-499.0}) == 0.0);
  CHECK(analog::quantity_of(a, {500.0}) == 0.5 && analog::quantity_of(a, {-500.0}) == -0.5);
  // An alternating input is always the size of the swing, whatever the sign of the scale, and a flat signal has none.
  config::AnalogSetting ac = analog_input("current");
  ac.mode = "ac"; ac.scale = -10.0;
  const double swing = analog::quantity_of(ac, {1000.0, 2000.0, 1000.0, 2000.0});
  CHECK(swing > 4.999 && swing < 5.001);
  CHECK(analog::quantity_of(ac, {1500.0, 1500.0, 1500.0}) == 0.0);
  // An empty set of samples measures zero rather than failing.
  CHECK(analog::mean({}) == 0.0 && analog::rms_about_mean({}) == 0.0 && analog::quantity_of(a, {}) == 0.0);
  CHECK(analog::clamp(5.0, 0.0, 1.0) == 1.0 && analog::clamp(-5.0, 0.0, 1.0) == 0.0 && analog::clamp(0.5, 0.0, 1.0) == 0.5);
}

// ---- the relay bank at its edges ----------------------------------------------------------------------------------------------------------------

static void test_bank_edges() {
  config::IoSettings io;
  config::io_defaults(io);
  for (std::size_t i = 0; i < io.relays.size(); ++i) io.relays[i].enabled = true;
  io.relays[0].name = "mains";
  io.relays[1].name = "generator"; io.relays[1].interlock = "mains";
  io.relays[2].name = "lamp"; io.relays[2].interlock = "ghost";    // a partner that does not exist holds nothing back
  io.relays[3].name = "fan"; io.relays[3].interlock = "lamp";
  relays::Bank bank(io);

  // The first and the last slot work, and the one after the last does not.
  const std::size_t last = io.relays.size() - 1;
  CHECK(bank.set(0, true) && bank.set(last, true) && bank.is_on(last) && !bank.set(last + 1, true) && !bank.is_on(last + 1));
  CHECK(bank.name(last + 1) == bank.name(0) && bank.name(1000) == "mains");   // a slot that is not there reads as the first one's name
  CHECK(bank.find("mains") == 0 && bank.find("generator") == 1 && bank.find("Mains") == -1 && bank.find("") == -1 && bank.find("ghost") == -1);

  // The partner that is closed blocks, both ways, and opening is never refused.
  CHECK(bank.blocked_by(1) == 0 && !bank.set(1, true) && !bank.is_on(1));
  CHECK(bank.set(0, false) && bank.set(1, true) && bank.blocked_by(0) == 1 && !bank.set(0, true));
  CHECK(bank.set(1, false) && bank.set(0, true));
  // A partner that does not exist, and a relay that is not enabled, never block.
  CHECK(bank.blocked_by(2) == -1 && bank.set(2, true));
  CHECK(bank.set(3, true) == false && bank.blocked_by(3) == 2);                // "fan" against the closed "lamp"
  io.relays[2].enabled = false;
  relays::Bank without_lamp(io);
  CHECK(without_lamp.set(3, true) && without_lamp.blocked_by(3) == -1);       // a partner that is switched off is not closed
  CHECK(!without_lamp.set(2, true, true) && !without_lamp.is_on(2));          // and forcing a relay that is not enabled does nothing
  // A forced close is not held back and does not open the partner.
  relays::Bank forced(io);
  CHECK(forced.set(0, true) && forced.set(1, true, true) && forced.is_on(0) && forced.is_on(1));
  forced.open_all();
  CHECK(!forced.is_on(0) && !forced.is_on(1) && forced.blocked_by(1) == -1);

  // The state of a slot that is not there: no pin, open, and for the level of a slot that is not used the relay is open.
  CHECK(bank.pin(last + 1) == -1 && !bank.pin_level(last + 1) && !bank.open_level(last + 1) && !bank.enabled(last + 1) && bank.blocked_by(last + 1) == -1);
}

int main() {
  test_relay_names_and_topics();
  test_link_watch_edges();
  test_analog_channel_limits();
  test_analog_quantity_edges();
  test_bank_edges();
  std::printf("%d checks, %d failures\n", checks, failures);
  return failures == 0 ? 0 : 1;
}
