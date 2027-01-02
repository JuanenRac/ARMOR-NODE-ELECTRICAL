# Changelog

All notable changes to this project are documented here.

## [Unreleased]

### Added

- `remote.require_sig` (off by default): the relays then take only orders of the broker signed with the node's command key. The server does not sign relay orders yet.

### Fixed

- The diagnostic package no longer rewrites the names of its fields when a password or user name is an ordinary word, and says how many settings did not fit (`omitted_entries`).
- The build checks no longer pass without looking: tasks named at start-up, large buffers named by a constant or written as `std::array`, the release file, the build folder of a local image and a broker check with no message.
- A retained order found on the broker is ignored instead of being carried out again at every connection.
- A signed order that has been pushed out of the memory of nonces is no longer taken again while the node runs.
- A password that merely begins with `enc1:` is kept as the text it is.
- A new address of the firmware store drops the access token given for the old one.
- A maintenance window of up to eight hours is announced whole, not cut to one hour.
- An update or a diagnostics download with too little memory answers `no_memory` instead of restarting the node.
- A settings answer too long for Bluetooth is now answered with `too_long` instead of nothing.
- A restart ordered while it has to wait is looked at again before it happens, and is reported as rejected when it is no longer wanted.
- The footer of the panel stays on narrow screens.
- New HTTPS connections are closed while memory is low, as the other listeners already did.
- A new image is confirmed only after the panel answers and the node has an address, by the rule the host tests check.
- After one relay of an interlocked pair opens, the other one now waits a dead time before it may close (`interlock_dead_ms`, 500 ms by default; it does not replace a mechanical interlock).
- The panel updates the state and the button of each relay, and the counters of the second serial line, without being reloaded.
- The task that watches the contactors no longer waits for the random generator while an analog input is being read.
- In the switching image no relay, input, radio or meter can take a pin of the contactors; one stored on such a pin is turned off at start.
- An analog input at the top of the converter's range, or with no signal where a bias must show, is reported as an error instead of a reading.
- On a narrow screen the panel shows the account, the language and the sign-out button again.
- The help of the button that downloads the settings now says that the passwords of the networks are in the file.

### Changed



- The figures of the READMEs are brought up to date with the code, in the eight languages.
## [0.7.0] - Protected broker and security changes

### Fixed

- Changing the address or the port of the MQTT broker (or adding a backup broker) now needs HTTPS and the password again, so that a stolen session cannot hand the node to another broker; setting the first broker of a new node does not.
- Erasing the key of the orders, switching off the board checks of a firmware, offering the panel with less HTTPS and changing the networks that may use it now need HTTPS and the password again, like the other protections.

### Changed

- The setup code and the PIN shown as an example in `docs/SETUP_CODE.md` are made-up values.
- **Sample data:** the tests and examples use invented names and addresses.
- **New screenshots:** the pictures of the README and of the guides were taken again from the current version, on made-up sample data.
- Docs: the firmware page says that the firmware boots on a real board and no longer carries an old test count.
- **What has been proven on real hardware:** the manifest says bench evidence: the node boots on a real board; no meter or contactor has been connected.
- **The pictures of the web panel are taken again:** they showed an earlier version of the panel; they are the real panel over made-up data.

## [0.6.9] - Edge tests of the keyed hash, the JSON reader and the meter result, and the author header on the code files

### Added

- **Host tests of the exact limits and of the failures around the relays and the analog inputs:** the names and topics a relay accepts (32 characters, the first character, a topic that is nearly right), how long the broker may be out of reach before a relay opens (the exact moment, no wait, the largest wait), the numbers an analog channel is held to (volts, amps, watts and the energy at their edges, a value just under the zero limit) and the relay bank at its last slot, with a partner that is not there or is switched off, and when forced. Tested on a computer; nothing was tried on a board.

### Changed

- **Host tests for the edges that no test reached:** the keyed hash with a key of exactly one block, one byte more and a longer one (against the published test vectors), the hexadecimal reader with every kind of bad text, the JSON reader with every escape, a cut or lone surrogate, cut numbers, a number past what a double holds (the document is refused), not-a-number and infinity in the whole-number reader, a value that is not an object, and the names of the last meter results and of a network layout out of range. Tests only; nothing in the firmware changes. Not run on a board.
- **The code files carry the header of authorship:** the name of the repository and the path of the file, the author with the mail and the licence, in the comment style of each language (comments only, no change of behaviour).

- The name and e-mail of the author are now in the file headers and at the start of the README.
- **The workflow that fetches the other repositories tries a failed clone again:** up to three attempts with a short wait, so a network hiccup no longer turns the run red.

- **The task-stack guard follows the shared base:** its table knows the `mqtt-pace` task, and the base marker of the node says so.
- **The two application slots are 5 MB (were 3 MB) and the partition table has room to grow:** settings store 128 KB, core dump 256 KB, `ota_0` and `ota_1` of 5 MB each and a data reserve up to the end of the 16 MB flash (`partitions.csv`, shared with the other nodes). The panel upload and the update from GitHub no longer carry a fixed limit: the size of the slot is read from the partition and an image that does not fit is refused with `image_too_big_for_slot` (told in the panel in eight languages, with the size of the slots in the help of the update). The offsets move, so the first installation of this table is by cable with the complete image on an erased flash, after saving the settings with `config/export` and importing them again; the steps are in the documentation. A node that keeps the old table still takes an update over the air that fits its 3 MB slots.

- **The shared update code can also install an image that does not come from GitHub** (`sync_firmware_base.py` of ARMOR-COMMON); only the panel uses it. Not tried on a board.

## [0.6.8] - Shared firmware base and latest changes

- **The shared firmware base follows the contract of the server alerts:** the wire check of the messages knows the new cases; `firmware_base.lock` and the shared files are the ones written by `sync_firmware_base.py` of ARMOR-COMMON. Not tried on a board.
- The README files were regenerated: the figures and the descriptions follow the code.
- **No workflow runs on a timer any more:** the scheduled triggers (and the notice sent to the central dashboard, where there was one) are removed, so GitHub Actions only works on the software of this repository when it changes or when a person starts it.

## [0.6.7] - The question to the server's store of firmware packages

- **The node can ask the server's store of firmware packages whether a newer version exists (off by default):** new settings `firmware_store.check` (the switch), `firmware_store.url` (an `https://` address, nothing else) and `firmware_store.token` (sealed like the other secrets; the panel, the log, the status and the diagnostic package only learn that one is set). A token already set for the node's direct API (`remote.token`) stands in when none is set here. The broker page has the box and the two fields, the Update page has the button "Look for an update" (`POST /api/v1/store/check`, asked about with `GET`) and the notice "version X available" (also in `firmware_store` of the status). It asks only when the button is pressed, never on a timer, over HTTPS and trusting only the authority kept for the broker; it installs nothing (the installation stays on the update path that is there, with its signature and hash checked on the node). Texts in the eight languages. Tested on a computer; not tried on a board.
- **The shared firmware base follows the contract of the battery service:** `armor_wire.hpp` and `firmware_base.lock` are the current ones written by `sync_firmware_base.py` of ARMOR-COMMON (the messages of the service sessions of a battery, with synthetic keys, serial conflicts and linked moves). Nothing changes in how the node behaves.
- **The shared firmware base brings the question to the server's store of firmware packages (off by default):** `core/store_check.hpp` builds the request of `/api/v1/firmware/store/check`, reads and checks the answer, decides by the comparison of versions whether a newer one is kept and holds the notice in RAM, with its host test. It is not connected to the panel or the network client yet, so the node's behaviour does not change; the shared messages file also follows the contract.
- The shared wire check knows the messages that change the settings of a battery port of a solar node.
- **The shared firmware base follows the contract:** the wire check of the messages knows the further readings of the solar node (the chemistry and cell limits of a battery port, the identity and clock of a battery module, the phases and grid direction of an inverter and two more protocols). This node does not use them; `core/armor_wire.hpp` and `firmware_base.lock` are written by `sync_firmware_base.py` of ARMOR-COMMON.

## [0.6.6] - Second lock on the panel of the node

- The README is made again from its shared source: the protections that are on by default and the current number of tests.
- **A session alone can no longer change the firmware or take the secrets:** a firmware uploaded by hand, a change or copy of the firmware slot, the download of the settings and any save that switches a protection off now need HTTPS and the password again (`security.sensitive_lock`, on by default, also on a node already set up).
- **Signed firmware, signed orders and sealed secrets are the default** on a node set up from now on (`security.ota_require_sig`, with a box for the `.sig2` file in the panel; `security.control_require_sig`, which applies once the node has a key; `security.seal_secrets`). A node already set up keeps what it has stored, and its panel says which protections are off.
- **The downloaded settings leave out the key of the orders** unless a box asks for it.
- **The set-up code and the PIN of a Bluetooth pairing are no longer written to the log**, which any signed-in person can read; they are shown on the USB console.
- The reader of the shared messages is the current one.
- The CI fetches the sibling repositories from the server and the owner it runs on, so it also works on a copy of the ecosystem hosted somewhere else.
- **The other firmware slot is only started when its image is proved:** signed with the key of the releases for this board, or already run and confirmed on this node (shared firmware base, `core/slot_trust.hpp`). A copy of the running image carries its proof; an image that is refused, or whose download, upload or copy is cut, is always erased; neither order is taken while the running firmware is not confirmed. The setting `security.ota_invalidate_rejected` is still read but no longer does anything, and its box left the web panel. An image left in the other slot by an earlier firmware, with no record, is not started by hand. Tested on a computer; not tried on a board.
- **Shared firmware base: large objects live in the heap** (the kept settings and the ring of the log), as in the touch panel, so a chip with external RAM keeps them there; a chip without it behaves as before.
- **The answer over the USB cable (Improv) states the chip of the image:** the device information is taken from the build target of the shared firmware base instead of a fixed `ESP32-S3`. Rules tested on a computer; not tried on a board.

## [0.6.5] - Wi-Fi access point choice, password eye, release file checks, current contract reader and a command key required to switch

- **The Wi-Fi station joins the strongest access point of its network:** it searches every channel instead of taking the first one it hears, for the main network and the backup ones, and the network status keeps more figures to tell causes of a weak signal apart (shared firmware base). The weak-signal watch of the base stays off: this node has no setting that turns it on. Host tests of the rule; not tried on a board.
- **The generated reader of the messages is the current one from the shared base:** it knows the absent mark of a battery module and the list of absent modules of a stack, so the battery vectors of the shared contract pass again.
- **Every password, PIN and key field of the web panel has an eye:** the settings, the users page and the other fields that hide what is typed can show it and hide it again, with the label in the eight languages (the sign-in and set-up screens already had it). A new check (`tools/check_password_eye.py`, run by its own workflow) fails when a password field is added without one.
- **The files a release publishes are checked as a node would read them, before and after publishing:** the firmware build shapes its images as a release (the image, its `.sha256` and its signature file) and reads them against the names the firmware builds, and a new workflow reads every published release by its public addresses: each image has its hash and its signature, the hash is that of the image, the image is of this project and version, and the signature verifies against the key the firmware trusts. A release that a node could not install now turns a run red instead of being found on a board. The shared check is `tools/ota_assets_check.py` of ARMOR-COMMON; the signature is signed locally, so a build can only check its shape.
- **The switching image requires a command key by default:** the build option `ARMOR_SWITCH_REQUIRE_KEY` is now on (it was off), so a switching image built without changing it adds the transfer switch as not allowed on a node that has no `command_key`: every close is refused and the state says `switching_enabled` false. Migration: whoever builds the switching image must give the node a `command_key`, or turn the option off in the menu "Switching image" (bench only). Images that are published are not affected (they never carry the switching code). Host test only; nothing has run on a board.

## [0.6.4] - Safer web server, selectable address and switchable backup networks

- **A fixed address that gets no answer from the gateway opens the rescue network:** with `system.gateway_rescue` on (the default) and a fixed address, a node that hears nothing from its gateway (a ping, the gateway's answer to an address request, or its broker) for `system.gateway_rescue_after_s` seconds (300 by default, 120 to 3600) opens its set-up Wi-Fi network, with its password, so the address can be corrected; nothing is erased, and it closes when the gateway answers again and never under a firmware upload. The rule is shared with the other nodes and tested on a computer; the panel offers both settings in the eight languages. Nothing here has run on a board.
- **A firmware uploaded by hand can be required to carry its signature:** the new setting `security.ota_require_sig` (off by default, as before) makes the upload in the panel refuse an image unless the header `X-Armor-Signature` holds the signature of its manifest (project, board, version and hash, made with the key of the releases), checked like an update from GitHub; the refusal is `422 bad_signature`. Panel text in the eight languages, host tests. Nothing here has run on a board.
- **The switching image can be made to require the command key by a setting:** `switching.require_key` (off by default) does what the build option `ARMOR_SWITCH_REQUIRE_KEY` does, without a new build: with no command key the transfer switch is added as not allowed and every close is refused. Panel text in the eight languages, host test. Nothing here has run on a board.
- **Shared firmware base brought level with the solar node:** `github_update::writing()` and the check of the status LED (only where a node has one) are in the base, so the copy of this node matches it again. Tested on a computer; no board.
- **A refused request no longer leaves its body to the server's own clean-up,** which read it without any limit (a byte every few seconds kept the only thread of the server whatever the first limits said): what is left of a body is read away with 20 s at most and the connection is closed if it is not done. The login takes a kilobyte of body and the firmware upload has a total limit of 60 s plus 1 s per 2 KB. Tested on a computer; not tried on a board.
- **A request body sent drop by drop no longer keeps the panel mute:** besides the fifteen seconds without a byte, the whole body now has 20 s plus 1 s per KB. Not tried on a board.
- **Larger stacks for the tasks of the web server** (18 KB for HTTPS, 16 KB for HTTP, the sizes of the solar node, where the smaller ones overflowed on a board): a login or a save of the settings had the same sizes here. It takes up to 14 KB more of internal memory; not tried on a board.
- **The help of the Overview page no longer speaks of ports,** which this node does not have, in eight languages.
- **The web server task uses less of its stack:** the copies of the settings its requests make (more than a kilobyte each) are on the heap now, and a host check refuses a new one on the stack. Not tried on a board.
- **Each backup Wi-Fi network and backup broker can be switched off** without losing it: its name, address and password stay saved (and in the copy of the settings), and the node does not try it or check it. What was already saved stays on. Tested on a computer; not tried on a board.
- **Panel: the address of the node can be chosen on every board.** DHCP or a fixed address, mask, gateway and DNS on the *Network* page (it was hidden or incomplete away from the cable: a Wi-Fi board could not be given a fixed address) and, new, on the first screen (set-up). The panel says that it applies after a restart and how to get back to a node with a wrong address.
- **An update from GitHub no longer erases the whole slot before the first byte:** each part is erased just before it is written, the other tasks get a turn between pieces, and an install that lasts more than 15 minutes is given up. Not tried on a board.
- **The sign-in and set-up screens keep what is typed when the language changes:** user name, password, the ticks, the set-up code and the Wi-Fi of the first set-up were emptied by choosing another language. What was typed stays only in memory and is forgotten once the node has taken it. A shared test draws both screens in the eight languages. Not tried on a board.
- **The Network page holds only the network** (connection, address, name, web access). The clock, Bluetooth, the periodic restart, the security of the node and the backup of the settings are on a new Configuration page, with its help topic, in the eight languages. Not tried on a board.
- **The shared firmware base follows the contract:** the wire check of the messages knows `cells_balancing` of a solar battery module (the file `core/armor_wire.hpp` and `firmware_base.lock` are written by `sync_firmware_base.py` of ARMOR-COMMON).

## [0.6.3] - A panel that does not stay stuck and garbled meter lines said

- **The shared tools read the output of processes as UTF-8:** `tools/status_lights.py`, `tools/sync_manifests.py` and `tools/universal_readme_check.py` are the current copies; on Windows a character outside the code page no longer breaks a check.
- **The memory gate of the panel cannot stay shut for ever:** when the internal memory settled between the levels that close it and the levels that open it, new panel connections were refused until the node was restarted by hand, although the node kept reporting. It now also opens after about a minute over the closing levels. Tested on a computer; not tried on a board.
- **A web request that does not end is said:** when the panel's server has been on the same request for 20 seconds, one error line names it, with the internal memory at that moment, and the health report takes it to the server although the panel does not answer. A request that took 5 seconds or more is a warning in the log. The firmware upload and the core dump download are left out. Tested on a computer; not tried on a board.
- **No answer of the panel is sent while the sessions are locked** (a refused sign-in, a changed password): a slow browser could hold up the requests of everybody who was signed in. Tested on a computer; not tried on a board.
- **A meter line that is heard but never gives a whole reply is shown as garbled, not silent:** bytes that arrive and stay short of an answer (a wrong speed, a line held low, noise) now count as a bad reply, so the panel points at the speed and the wiring of the line instead of saying that nothing came. Host tests; nothing run on a board.

## [0.6.2] - A working update check and more internal memory

- **The look for a new version no longer answers "the request is too large":** GitHub's answer about a release grows with its files and its notes and passed the 24 kB the node kept. It is now read piece by piece as it arrives and only the tag and the names and addresses of the files are kept, so its length no longer matters (up to 512 kB). Tested on a computer with a real answer; not tried on a board.
- **More internal memory for the node:** the packets and structures of Wi-Fi and the network are taken from the external memory first, and the Wi-Fi library code that was kept in internal memory for speed now runs from the flash (the node does not need that speed), which frees about 18 KB of internal memory (the size report of the image). Not tried on a board.
- **The memory Bluetooth keeps when it is not used is given back to the node:** with Bluetooth off, or after its set-up window has closed, until the next restart. The log says the internal memory before and after. Not tried on a board.
- **The log says why a message to the broker is not written:** its size, how long it took and the internal memory at that moment; a broker error also says its type and the socket error.
- **The panel no longer shows an empty strip at the bottom of every page:** the bar for unsaved changes was visible even when it was hidden.
- **A file the panel asks for and the server does not register is now a test failure** (`tests/check_routes.py`).

## [0.6.1] - An HMAC-SHA256 Bluetooth PIN and current contracts

- **The shared project tool is the current one:** the copy follows the shared repository, which now knows the new solar panel node.

- **The Bluetooth PIN derived from the setup code is made with HMAC-SHA256:** the first four bytes of HMAC-SHA256 (setup code as key, `armor-ble-passkey` as message), modulo one million. **The PIN of this node changes** with this firmware (the setup code does not): read it again on the USB console or in the panel. A fixed or random PIN is as before. See `docs/SETUP_CODE.md`.
- **The shared CI workflow pins the current setup-java action:** the line follows the template of the shared repository.

- **The contracts it says it was checked against are 0.8.1.6:** the version that the node reports as the one of the contracts follows the pin of the shared repository after its latest green run of the reverse dependencies.

- **The screenshots of the README can be taken on a GitHub runner:** the manual workflow `screenshots.yml` (started by hand only, read-only token, no secrets) starts the stand-in of the node, takes the pages of the web panel with the Chromium of Playwright and keeps the pictures as an artifact; `ARMOR_SHOTS_CHANNEL=chromium` makes the script take that Chromium; `docs/SCREENSHOTS.md` says how to start it and use them.
- **The contracts it says it was checked against are 0.8.1.5:** the information message of the node carries the version of the contracts that the reverse-dependency run of ARMOR-COMMON last checked it against.

## [0.6.0] - Signed switching orders, fixed pairing PIN, set-up access point password, slot copy locks and a fault matrix

- **The Security and Updates lights of the Project status table follow the evidence ceiling:** they cannot be above what the Hardware row may show for the evidence of the manifest, and Security is never green; the rows that were higher are now orange in the eight READMEs, and `tools/status_lights.py` is the new shared copy.
- **The structure generator can write a figure read from the code:** `tools/make_structure.py` resolves `{{fact:NAME|LAST}}` in the descriptions of `docs/structure.json` where the documentation tools are next to the repository, and writes LAST (the figure it had when last written) everywhere else, so a repository still builds on its own.
- **The README no longer types the number of checks the host programs count:** the Tests row of At a glance, the Tests badge and the build sentence give the host test programs and the Python checks that `ctest` registers, read from the code; the total of checks changes with every test and was only ever a typed number.
- **The file tree of the README is drawn from the structure source:** the text tree in the eight READMEs is generated from `docs/structure.json`, the file that also draws the picture, so the two cannot disagree.
- **The README trees list `firmware_base.lock` and the architecture picture is redrawn with rounded coordinates:** the file that records the version of the shared base this copy was synced from appears in the text tree of the eight READMEs, and the legend positions of the picture carry no floating-point noise.
- **The repository structure picture lists `firmware_base.lock`:** the file that records the version of the shared base this copy was synced from now appears in the picture, in the eight languages.
- **The shared tools of the manifest and the status lights gain an opt-in strict check of the evidence:** `sync_manifests.py` and `status_lights.py` take `--strict-evidence` (off by default; `ARMOR_STRICT_EVIDENCE=1` switches it on for `armor_ci_validate.py`).
- **A refused firmware can be erased from its slot:** the setting `security.ota_invalidate_rejected` (off by default, shown in the web panel in eight languages) erases the first sector of the slot a downloaded image was written to when that image is refused after it was complete (another project, another version than the release, not newer, a bad signature, or no way to boot it) and when a copy of the running slot does not end well, so a later fault cannot start it. The slot that runs is never touched.
- **The Bluetooth pairing PIN can be a fixed one:** `ble.passkey_mode` now also takes `fixed`, with the six digits in `ble.passkey_pin` (kept and sealed like the node's passwords, never shown by the panel; the mode needs the PIN). The default is as before: the PIN derived from the setup code.
- **The set-up access point can have a Wi-Fi password of its own:** the new setting `ap.setup_password` (8 to 63 characters, a secret, shown in the web panel) replaces the setup code of the label as the password of the access point a node without users opens. Empty by default, so nodes already installed keep their password; with it set, the code of the label no longer opens that Wi-Fi.
- **The panel shows the switches of the signed orders:** the web panel gets the key of the signed orders (`command_key`) and the switch `security.control_require_sig`, in eight languages.
- **The signature code is the shared one:** `core/command_sig.hpp` and `core/hmac_sha256.hpp` come from the shared firmware base. The orders to the node itself (restart, pause, standby...) can require the signature of the server with the new setting `security.control_require_sig` (off by default; it uses `command_key`, and with no valid key every order is refused).
- **The simulation bench keeps a matrix of the faults it played:** the run writes a report of which fault of the bus passed, failed or was not run, prints it as one line of a bus-by-fault matrix in the summary of the run, and keeps both files as an artifact for two weeks. The matrix says what the simulated bus covered; it says nothing about the real equipment.
- **The switching image can be built to require a command key:** the build option `ARMOR_SWITCH_REQUIRE_KEY` (off by default) makes a node without a `command_key` add its transfer switch as not allowed, so every close is refused and the state says `switching_enabled` false. Host test only; nothing has run on a board.
- **The result of a switch command carries the real time when the node has it:** `timestamp_ms` of the result is the time since 1970 once the clock is set, and the time since boot only while it is not (before, it was always the time since boot, so a server comparing it with its own clock saw it years in the past). Tests for both cases.
- **The copy of the running firmware to the other slot waits for an install or a manual write that is on:** `start_copy()` takes the same lock as `install()` and the manual writes (not only the flag of its own job) and gives it back when it ends, so two writers can no longer open the same slot.
- **The manual firmware upload and the change of boot slot take the same lock as an installation from GitHub and a copy of the slot:** only one of them writes or reads the slot at a time (a second one is answered `409 ota_busy`), and the buffers of the upload and of the slot check are no longer shared between the two web servers. Before, an upload could overlap another writer or an upload through the other server and end in a corrupt image. Not run on a board; the build is checked in CI.
- **The header of the switch layer says where it is linked:** it is part of the switching image only, not of the published images, as the switching document already explains.
- **The order channel of the node can check a signature before it reads anything:** `node_control::Options` has an optional `authorize` hook that sees each order that arrives on `armor/control/...` and drops it, before it can arm anything, when the node says no. A node that does not set it behaves as before.

## [0.5.9] - A switching image kept off by default, signed switch commands and board-guarded uploads

- **A switching image, off by default and never published:** `ARMOR_SWITCHING=1 bash tools/build_node.sh generic <board>` builds the generic image with `CONFIG_ARMOR_SWITCHING=y` (`main/switching.cpp`, `sdkconfig.switching`, the menu "Switching image"): one `transfer` switch with two coil pins and two auxiliary-contact pins, driven by `SwitchSet` from the signed commands on `armor/electrical/<node>/command`, with the answer on `.../result`, the pins set to open before they become outputs, written again every 20 ms and never both energised, every switch opened while the node is paused or in standby, and `switching_enabled` and `switches` in the state message (`Runner::set_switch_provider`, `SwitchSet::open_all`, tested on a computer). The manual workflow `switching-build.yml` compiles it for both boards and keeps the file for a week. Every other image keeps empty stand-ins. Nothing has run on a board.
- **The test against a real broker retries the start of the broker:** `tests/check_mosquitto.py` (from the shared firmware base) makes up to three attempts to start Mosquitto, 1 s and 2 s apart and each on a new port, before it reports `mosquitto did not start`. Only the start is retried, never the checks that follow.
- **The shared firmware base is brought up to date:** the readers of the messages know the system summary of a solar gateway and the notice of the network node, and the rule that decides when the broker client restarts and when it moves to the next saved broker lives in one tested place (`core/broker_failover.hpp`, with its host test). No change of behaviour is meant.
- **The Bluetooth pairing PIN can be random, behind a setting that is `derived` by default:** `ble.passkey_mode` set to `random_display` makes a new six-digit PIN for every pairing, shown only on the node's own console (the setup banner and `GET` of the PIN say so instead of showing a PIN). Derived, the PIN is the one from the setup code, as before.
- **The node can take only the switch commands the server signed:** with a `command_key` in its settings (the key of this node that an administrator reads with the token of the node while the server's option `commands.require_sig` is on; a secret, shown only as `command_key_set`), the switch set checks that a command ends with a `sig`, the HMAC-SHA256 of `armor-command-v2|` and the payload without the ending with that key, that its `nonce` is not among the last 32 and, with a valid clock, that its time is within two minutes; a command that does not verify gets no answer and `last_verdict()` says why. Without the key nothing changes. New `core/command_sig.hpp` and `core/hmac_sha256.hpp` (no clock, flash or radio) and `tests/test_command_sig.cpp` against the vectors of ARMOR-COMMON, every change of a byte, the freshness, the memory of nonces and the settings. The switch set is not yet connected to the radio of a board, so nothing of this runs on a board yet.
- **The firmware upload is guarded against an image made for another board:** a new check (`ota_board`) reads the panel's server and fails when the chunks are not scanned for the board mark, when the decision is taken after the new slot is set as the boot slot, when a wrong board is not answered with 422, or when the switch to the other slot does not look at the mark of that slot; it also tries damaged copies of the source to show the guard fails
- **The shared wire header gives the followed object number of a vision event a ceiling:** `track_id` is at most 9007199254740991 (copy of the shared firmware base, with its lock).
- **The host check of the shared firmware also refuses a sign-in that hashes the password while the lock of the settings store is held** (synchronised from the common base, with its lock file updated).

## [0.5.8] - Shared base lock and power-cut tests

- **The way back to the first saved broker is decided in one place and tested on a computer:** a node that works on a backup broker asks, every half hour, whether the first one answers again and goes back only when it does (leaving a broker that works for one that is still down cost a minute of silence each time); the rule is `linkwatch::BackupReturn` and the node's task only counts its rounds and connects. The radar node had the old behaviour (it went back without asking) and now has the check too.
- **A check keeps the converter shared:** every file of the node that reads the converter must take its lock and the random generator takes it before it switches the noise source on, which reconfigures the converter; the host tests fail if an edit reads the converter without it.
- **A Wi-Fi search on a node that uses the cable no longer takes its address away:** when the station loses its network on the s3-eth board in the Ethernet or the Ethernet-with-access-point layout, the link and the address that came from the cable stay as they are (before, a search of networks in the access point mode marked the node as having no address and cut the broker link); the rule is `netplan::after_station_lost` with host tests for every combination of the flags.
- **The switching rules are tried against power cuts at random moments:** a seeded run drops every coil, lets the contactors fall open and starts a controller that knows nothing, and checks that it energises nothing by itself, that an arm from before the cut is gone, that a request that was not armed is refused and that the two sources are never closed together on the way.
- **Where the setup code comes from is decided in one place and tested on a computer:** the identity of a node (its name, its setup code and the code derived from the fleet secret) is the Wi-Fi station MAC address on both boards, whatever cable is plugged in, and the order of the sources (the fleet secret, the code of the image in capitals, the code kept in flash, a random one that is kept) is `core/auth.hpp`; the node's start-up only asks it. Host tests cover the MAC that is used, a secret that is too short, a failing HMAC and every source in its order.
- **The gateway watch stands down for a router that never answers a ping:** many routers drop ICMP, and with the optional watch on such a node would have reassociated every minute for ever. A gateway that has never answered since the node got its address now gets one fresh association and then the watch stands down (`stood_down()`); a gateway that answered once and later goes silent is still an outage every time, and a reply or a new address starts the judgement again. Host tests cover the router without ICMP, the gateway that goes silent after answering and the new address.
- **Waits before a retry and Improv over the cable are settings of the node, and the health report names the task with the least stack:** the settings gain `retry` (the first wait and the ceiling for a lost Wi-Fi network and for a lost broker, and the scatter; the defaults are the waits the firmware always used) and `improv.mode` (`setup`, the default, listens for a Wi-Fi network from an ESP Web Tools page only while the node has none stored; `always`; `off`), and the report to the server carries the optional `stack_min_free` and `stack_min_task`. Shared with the other nodes; host tests of the settings, of the rule for when Improv listens and of the report.

## [0.5.7] - The readers and writers of the messages are tried with every member of their contract: a new test program (`test_wire_full`, shared with the other nodes) reads and writes back, for every message, documents that hold every member the schema

- **The readers and writers of the messages are tried with every member of their contract:** a new test program (`test_wire_full`, shared with the other nodes) reads and writes back, for every message, documents that hold every member the schema declares and documents that leave out about half of the optional ones, and feeds the decoder of the text patterns text that is not UTF-8; a new test program (`test_cover_edges`) tries the lines of the meters that are not in use, the names of values that no rule produces, a command whose every field is wrong in turn, a switch that is refused, a token of the wrong size and a source of random bytes that fails; the branch coverage of the generated reader and writer goes from 79 % to 88 %, the floor goes from 97.9 % of the lines and 87.8 % of the branches to 99.0 % and 91.4 % (measured 99.3 % and 91.7 %).

- **More of the shared rules are tried:** the shared test program covers the diagnostic package, the release signature text, the topics and the Bluetooth frames branch by branch; the floor of the branch coverage goes from 86.9 % to 87.8 % (measured 88.3 %).

- **A floor for the test coverage of `core/`:** the workflow `coverage-floor.yml` builds the host tests with gcov counters, runs them and fails when the lines or the branches they execute fall below `docs/coverage_threshold.json` (floor: lines 97.5, branches 86.9; measured 98.0 and 87.4). Raising it is a change of that file with a figure measured by a run of the workflow.

- **More tests of the rules the nodes share:** `tests/test_shared_more.cpp` (the same file in every node) tries the words of the health report and each optional part of it, and has the generated reader of the contract accept and write back a full report; the report of a dirty start (every cause, the guard's records, the out-of-memory and the last look before a crash); the reading of the settings kept in flash (a field that cannot be accepted is left out, the rest is kept); and the operations of the Bluetooth channel with a stand-in for the radio and the storage (who may ask what, the set-up, the throttle on wrong passwords per phone and for all of them).

- **The shared wire header knows the field `challenge` of the voice turn result:** the generated `core/armor_wire.hpp` (copied from ARMOR-COMMON) describes the optional number of two to six digits that the voice service sends in the mode `challenge` of its silence confirmation. This node does not use it; the copy only follows the contract.

- **The log hook no longer takes 224 bytes of the stack of every task that logs:** the line is formatted into one static buffer shared by all the tasks (tried, never waited for, with a small buffer on the stack as the way out), so the tasks with 3 KiB of stack have room and the lines of the panel's log are cut at 383 characters instead of 223. The rule of what is kept is `core/log_line.hpp`, host-tested.

- **A sign-in no longer holds the lock of the settings while the password is hashed:** the hash (10 000 rounds) is computed on a copy of the users, so the other tasks that read the settings do not wait for it (shared firmware).

- **A watch on the Wi-Fi link by ping, off by default:** the build option `ARMOR_NET_LINK_WATCH` (menuconfig, A.R.M.O.R. node) makes the station ping its gateway every 20 s and force a fresh association after three rounds in a row without a single reply, for routers that leave the node "connected" but unreachable until it is reset by hand. One reply in a round is enough (a lost packet is not an outage). The rule is `core/link_watch.hpp`, covered by the new host program `tests/test_link_watch.cpp` (rounds with lost packets, the limit, the count cleared by an answer, a seeded long run); the shared file is kept equal in the five node projects.

- **The stop bits of the meters' serial line can be set:** `bus.stop_bits` and `bus2.stop_bits` (1 or 2, 1 by default, written to the settings file only when 2) so a PZEM-017, whose sheet asks for two stop bits, can be read; the value is checked with the rest of the line and tests cover the range and the round trip. Reading a real meter that way is still to be checked on a bench.

- **A shim for the simulator's MQTT output:** `tests/mqtt_shim.cpp` is built from the same core files as the firmware (the PZEM Modbus decoder and the writer of the electrical message) and prints the messages the node would publish for the replies of the meters, so ARMOR-SIMULATOR can send them to a real broker and the server bench can check that the real server takes them. No board is involved and nothing here has run on one.

## [0.5.6] - Simulation bench: tests/simbench.cpp is built from the same core files as the firmware and is fed by ARMOR-SIMULATOR (python -m armorsimulator.nodebench --bus pzem) with the Modbus-RTU replies of the PZEM meters (flipped bits,... (and 1 more changes)

- **Simulation bench:** `tests/sim_bench.cpp` is built from the same core files as the firmware and is fed by ARMOR-SIMULATOR (`python -m armor_simulator.node_bench --bus pzem`) with the Modbus-RTU replies of the PZEM meters (flipped bits, exceptions, silence, short or long replies, another meter's reply, impossible readings), and the answers are compared with what the documented rules require. The workflow `Simulation bench` runs it on every push, with no board and no ESP-IDF.
- **The messages are tested against a seeded oracle:** the shared firmware now carries the readers and writers that ARMOR-COMMON generates from its schemas (`core/armor_wire.hpp`) and a host test (`tests/test_wire.cpp`) that reads the seeded cases of the contracts (each with the verdict of the Python validator) and checks, with the compiler and the flags of this project, that the generated validator, reader and writer agree on every one, and that the parser of this node for the switch command never accepts what the contract refuses. The shared control order is checked the same way.

## [0.5.5] - The health report says which contracts the firmware was checked against: new main/contractversion.hpp (the number the shared repository pins and a test there compares) and the shared health report now carries it as contract,... (and 3 more changes)

- **The health report says which contracts the firmware was checked against:** new `main/contract_version.hpp` (the number the shared repository pins and a test there compares) and the shared health report now carries it as `contract`, so the server and Studio can warn about a node built against other contracts. The shared firmware files are copied again from the shared repository.
- **A command id is sixteen lowercase hexadecimal digits, as in every command of the family:** the node refuses a switching order whose `command_id` has another form (the server has always issued ids of that form); the token of a two-step order keeps its own rule. `core/control_gate.hpp` (shared) says the same for the control orders.
- **The launchers find the shared repository through `ARMOR_COMMON_DIR`:** `build`, `build-test`, `test` and `run` (`.sh` and `.bat`) use the folder named by that variable when it is set and the sibling `ARMOR-COMMON` folder otherwise, so a checkout with another layout builds without changing a file.
- **The README shows screenshots of the web panel of the node:** four pictures with a sentence under each, in the eight languages, taken headless against a stand-in node with made-up sample data by `tools/capture_screenshots.py` and listed in `docs/screenshots.json`; the pictures weigh at most 400 KB each.

## [0.5.4] - A firmware for the other board is refused when it is uploaded, the analog inputs can be read as a stream with a calibration each and the Zigbee bridge is watched by the task watchdog

- **A firmware for the other board is refused when it is uploaded:** both boards (Wi-Fi and Ethernet) run the same project, so the name inside an image could not tell them apart, and a Wi-Fi image on the Ethernet board left the node off the cable for good. Every image now carries a small mark with the board it was built for (`core/image_board.hpp`); the upload reads it while the image arrives and, before anything is installed, refuses an image that names the other board (422 `wrong_board`) and, unless the setting says otherwise, an image with no mark (422 `no_board_mark`); switching to the other slot refuses an image of the other board too. Two settings, both on by default and in the panel in eight languages: `security.ota_check_board` and `security.ota_require_board_mark` (turn the second off to go back to a version from before the marks). Tested on a computer with images cut at every possible place; nothing of it has been compiled into an image or run on a board.
- **The analog inputs can be read as a stream:** with `analog_stream.continuous` on (off by default) the converter fills a buffer by itself at a fixed rate and the effective value of an alternating input is taken over whole cycles of the mains, found by their zero crossings, so it no longer depends on where the window began; a lost frame throws the window away. The rate, the window, the number of cycles, the swing that counts and the frequencies that can be the mains are settings. The logic (`core/adc_stream.hpp`) is tested on a simulated converter; the driver code has not been compiled or run on a board.
- **Each analog input has a calibration:** a gain and an offset measured against a reference (`analogs.N.cal_gain` and `cal_offset_mv`, 1 and 0 by default), applied to the one-shot read and to the stream, with the panel fields in eight languages and the two-point computation (`from_references`) for the bench.
- **The Zigbee bridge is watched by the task watchdog** like the meters, the analog inputs and the relays; `tests/check_watchdog.py` checks that each of those tasks registers and feeds it.

## [0.5.3] - The documentation covers the sign-in limit and the old readings, the generated configuration is checked against ESP-IDF 5.5.5 and the counters of the host tests are exact

- **The documentation covers the sign-in limit and the old readings:** the configuration table of the README (eight languages) lists `system.login_limit_per_minute` (30 by default, 0 to 120), and the message guide says how the server uses `reading_age_ms` to set aside a channel whose meter stopped answering.

## [0.5.2] - The green frames of the Overview fit their text, the lights of Project status follow the evidence of the manifest and the node client tested against a real Mosquitto

- **The green frames of the Overview fit their text:** in the Overview cards (Hardware, Flash memory and the rest) each green frame is as wide as its content, stays on the right and grows to the left, so long texts in any of the eight languages are no longer squeezed; on a narrow screen the label goes above its frame.
- **The lights of Project status follow the evidence of the manifest:** the manifest says how far the repository has been shown to work (`evidence`: `host-test`, `simulator`, `bench` or `field`) and the validator fails when a light is above what that evidence and the maturity allow (`tools/status_lights.py`), so a green that never ran on real hardware cannot come back.
- **The tests play the node's MQTT client against a real Mosquitto:** `tests/check_mosquitto.py` (shared with the other nodes) checks, with the messages this node prints, the retained birth and last will, delivery to the server, the node's own order topic and that it cannot write on another node's topics; the CI installs Mosquitto and fails without it.

## [0.5.1] - Warning on the Wi-Fi page, the universal README and the live panel of the scripts

- **The Wi-Fi page warns when the node's own network is switched on next to the router connection:** the same notice the Overview shows (one radio, the network forced onto the router's channel) appears in the form as soon as both are on, in the eight languages.
- **The README follows the universal layout:** security (with the switching interlock and the safety notice), interfaces, configuration, testing, troubleshooting and roadmap sections and the architecture and repository-structure pictures, in the eight languages; the host test counts are the ones of a fresh run (19 programs, 5 Python checks).
- **The layout of the README is checked in the CI:** the validator runs the shared `tools/universal_readme_check.py` and lists, as a warning, what differs from the universal layout of the README.
- **The Overview of the README keeps its bullets apart:** two bullets that ran together are separate again, in the eight languages.
- **The pictures of the README come from shared tools:** `tools/make_architecture.py` draws `images/architecture.svg` from `docs/architecture.json` and `tools/make_structure.py` draws the Repository Structure (the text tree and the animated picture) from `docs/structure.json`; both measure every text, and `--check` fails when a picture, its description or the code it points to disagree. They are vendored from ARMOR-COMMON like the shared CI checks.

## [0.5.0] - The Overview boxes line up and the inter-processor tasks have more stack

- **The framed values of the Overview page have the same width:** each value fills the column next to its label, so the boxes of a card line up instead of having the width of their text.
- **The inter-processor call tasks have more stack:** `CONFIG_ESP_IPC_TASK_STACK_SIZE` is 2048 (the default left 532 bytes free in `ipc0` on a running node).

## [0.4.9] - The panel shows what the chip reads of itself

- **The overview of the panel shows what the ESP32-S3 reads of itself:** the temperature of the chip (from the sensor inside it) and, in the Hardware card, the CPU frequency, the radios of the chip (Wi-Fi and Bluetooth LE), the level of the brown-out detector and whether secure boot and flash encryption are on. The status of the node carries them as `chip_temperature_c` and, inside `hardware`, `cpu_mhz`, `wifi`, `ble`, `brownout_level`, `secure_boot` and `flash_encryption`; the new texts of the panel are in the eight languages.

## [0.4.8] - The system event task has room to work: its stack grows from 2304 to 4096 bytes

- **The system event task gets 4096 bytes of stack instead of 2304:** every network, Wi-Fi and Bluetooth handler runs in that task, and a running node left only 276 bytes free in it, which the live smoke test of the panel reports as too little. The setting is `CONFIG_ESP_SYSTEM_EVENT_TASK_STACK_SIZE` in sdkconfig.defaults, so a build directory made before it must be regenerated (tools/check_sdkconfig.py says whether the generated file carries it).

## [0.4.7] - Meter settings check, HTTPS adoption and optional sealing of secrets

- **The secrets the node stores can be kept sealed (optional, off by default):** the setting `security.seal_secrets` (in the panel, with its explanation in the eight languages) seals the passwords, tokens, keys, PINs and password hashes in flash with ChaCha20-Poly1305 (`core/secret_seal.hpp`, checked against the RFC vectors) and leaves everything else readable; turning it on or off rewrites the stored values one by one with nothing lost, even if the node stops half-way. The key is a record in the new `nvs_keys` partition: no eFuse is burned and the flash is not encrypted, so it does not protect against someone who holds the board, and a node installed with the earlier partition table keeps its secrets as they were. Tests on a computer cover the cipher, the settings in both directions and a stop in the middle.
- **Improv over USB says "provisioned" only once the node has joined the network, and gives the address of the panel:** the node leaves a mark, restarts to join, and the page is then told the state and handed `http://<address>/` (or `https://` when the panel serves only HTTPS), or that it could not connect after 45 seconds.
- **The boot-ROM pins are marked:** on the Ethernet board, GPIO 43 and 44 carry the chip's boot text at every reset; the pin lists say so in the eight languages.
- The diagnostic package carries the interval of the meter-settings check (`check_settings_s`).
- **The node reads the meters' own settings, for diagnosis only:** right after the first good reading of a meter, and then every `bus.check_settings_s` seconds (600 by default, 0 never; a field on the Meters page in the eight languages), it asks the meter for its holding registers (function 0x03: the stored Modbus address and the alarm thresholds of a PZEM-004T v3, the voltage alarms and the shunt range of a PZEM-017) and shows them in the panel and in the meter's status. It warns when the address stored in the meter is not the one the node uses. The request goes in the same turn as the meter's measurements, so it never takes the place of a reading, and a meter that does not answer it keeps being read with nothing counted against it. Nothing is ever written to a meter. Host tests cover the frames, the refusals and the schedule.

## [0.4.6] - Interlocked relays, wrong passwords per minute as a setting and the broker certificate from a file

- **Fixed: a node with stored settings no longer restarts in a loop at power-up.** The start-up code read the stored settings and the copy made before the last update on the stack of the main task (about 3 KB each, plus the reader's own copy); with settings stored the 16 KB stack overflowed and the node restarted again and again before it could start the network. They now live on the heap.
- **A relay can name another that must never be closed at the same time** (the two sources of one load, the two directions of a motor): a request to close one while the other is closed is refused with `relay_interlocked` (from the panel, the broker and the central alike), the node never opens the partner by itself, opening is always allowed, and nothing changes for a relay that names none.
- **The limit on wrong passwords per minute is a setting of the node:** `system.login_limit_per_minute` (30 as always, 0 for none, at most 120) with its field and its explanation in the panel in the eight languages; the limit of each address and of each person is not touched by it.
- **The certificate of the broker can be loaded from a file** on the Broker page (it is checked for the BEGIN and END lines, a private key is refused, and it must fit the 2048 characters the node keeps); nothing is sent to the node until the page is saved.
- **New checks in the host tests:** the Bluetooth session stays under its lock and a request or an answer never crosses to another connection (`check_ble_session.py`); the routes every node serves, the routes the panel calls and the stand-in node the panel is tried against agree (`check_routes.py`); the guard on the paths of a save also keeps the tolerant read of the stored settings, the serial set-up that makes the Wi-Fi the way in, and the answer to a release without an image for the board.
- **The universal image holds no fleet secret unless asked for:** `tools/build_node.sh generic` adds `secrets/generic.conf` only with `ARMOR_WITH_FLEET_SECRET=1`, names that image `*-local` and says it is never to be published, and a public build is refused when the configuration it ended with holds a secret or a set-up code; the option's help says the same.
- **The stand-in node of the panel test answers the routes the panel calls** (the update check among them) and the browser test checks the interlock.

## [0.4.5] - Diagnostics, watched meters task and reading quality

- The repository has a security policy, a code of conduct, a contributing guide and a support file.
- The banner follows the animated style of the ecosystem banners, with the name, the kind and the technologies of the project.
- **ESP-IDF 5.5.5 is the one version:** `tools/build_node.sh` uses the 5.5.5 container, and the firmware guide, the requirements of the READMEs and the manifest name it (it said 5.4 in places).
- **The meters task is watched by the task watchdog,** like the analog inputs and the relays: a bus read that hangs restarts the board instead of leaving every reading stale unseen.
- **Each meter channel says how old its reading is and how many requests failed** (`reading_age_ms`, `errors`), so the server can tell `0 W` from no data; the fields are optional in the contract.
- **How the last run ended:** after a start that was not clean (a crash, a watchdog, a sag of the supply, a failed allocation, a restart by the node's own guard) the health report carries the cause for the first ten minutes, so nobody has to be at the board with a cable.
- **The memory gate and the core dump in the health report:** whether new panel connections are being refused now and whether a core dump is waiting.
- **Crash report in the panel:** a crash writes its core dump (ELF, with a checksum, up to 32 tasks) to the `coredump` partition (128 KB in the table of the repository); the Update page has a *Crash report (core dump)* card for administrators to look at it, download it or erase it. A node flashed before with the older 64 KB table keeps it and may not fit a long dump.
- **Settings that survive an update:** right before a firmware is installed the node keeps a copy of the stored settings next to them, with the version that wrote it and a check number, and reads both with the tolerant reader at every start.
- **Diagnostic package and log on request:** an administrator can ask the node, through the server, for its `diagnostics` with `detail` `package` or `log` (the same two steps and one-time token as the other orders); the answer carries the memory as it is now and the tasks with the least stack they have had free.

## [0.4.4] - The node protects its memory, and the server can control it

- The checksum and the image are read again from GitHub: the HTTP request buffer is 4 KB, because the request that follows GitHub's redirect carries an address of about a thousand characters.
- **The node protects itself when its internal memory runs short:** the tasks it cannot do without (the broker link, the health report and the node's own work) are made at start-up and Bluetooth is started last; a guard looks for them and for the internal memory and, after a minute of trouble, says it (log and an immediate health report) and restarts the node once, cleanly - never more than three times an hour, then it stays up and repeats the alarm.
- **Bluetooth uses less internal memory and closes by itself:** the Bluetooth host stack is allocated in the external RAM and the controller is limited to the three activities it uses; in mode `setup` it switches off after 10 minutes (`CONFIG_ARMOR_BLE_SETUP_MINUTES`) with nobody connected, or two minutes after a node that has users gets an address, and frees its memory; it is not started when less than 40 KB of internal memory is free nor after a restart the node asked for itself.
- **New panel connections are refused while the internal memory is short** (under 28 KB free or a 12 KB biggest block, open again over 40 KB and 16 KB), before anything is allocated for them; the broker link and the node's work are not touched.
- **A failed allocation restarts the node cleanly once** and the next start reports `oom heap=<free>/<largest>`; during a firmware write, or twice within a minute, it aborts as before. A node that hands nothing to a connected broker for ten minutes restarts through the same limit of three an hour, then stays up, degraded.
- **Last will and birth, retained:** the node says `online` true on `armor/health/<node>` each time it connects and the broker keeps its last will (`online` false) there, so a server that starts later knows the state of every node (the radar node does the same on its presence topic).
- **Memory log and the figures of the health report:** the internal memory, the external RAM and the biggest block (see the Memory section of the node's firmware guide), with the stack of the telemetry task kept at 6144 bytes.
- **Smaller fixes:** the MQTT client of the radar node no longer restarts the node when it cannot be created (it tries again), the report of a sensor's firmware and mode is written under the same lock it is read with, the Improv page says `provisioned` only after the Wi-Fi network was joined, and `tools/check_sdkconfig.py` compares a build with `sdkconfig.defaults`.
- **The server can control the node:** restart, pause, resume, standby (kept across restarts, the node stays connected), identify, diagnostics and maintenance on and off, on `armor/control/<node>/command`, with a one-time token bound to the operation; there is no factory reset, no erase and no deep sleep. While the node is paused or in standby every relay is opened and none moves, whoever asks. The health report says what the node is doing. Rules and host tests are shared with the other nodes; nothing of it has run on a board.
- **Planned maintenance:** before the node goes quiet on purpose (a restart, a pause, a standby, a firmware install or copy, a panel upload) it publishes a retained `armor/control/<node>/maintenance` message (`node_maintenance`: active, why and for how long) so that the server holds back the node-offline alert for a bounded time, and clears it (retained too) when it is back; a node that boots into standby keeps saying so until it is resumed, and a window that is never closed ends by itself. The pure parts are in `control_gate.hpp` with host tests; nothing of this has run on a board.
- **The guard and the server's orders work together:** a node the server paused or put in standby is not restarted by the guard for a task it stopped on purpose (nor one with a restart order on its way; the memory rules stay in force), a restart that was ordered leaves a mark so the next start tells it from a restart of the guard and does not count it against the three an hour, the standby kept in flash survives a restart of the guard, and the planned-maintenance signal goes out before an ordered restart, an install and an upload.
- **Fixed:** the log line that closes the Bluetooth set-up window passed a text chosen at run time as the format of the message, which the logging macro does not accept at build time.

## [0.4.3] - Update from GitHub through long redirects, a richer help and the green frames of the Summary

- **Update from GitHub works again when GitHub answers with a long redirect:** the checksum file is fetched through a redirect whose headers add up to more than 5 KB, and the 4 KB header buffer made the HTTP client give up. The buffer is now 20 KB, which the memory settings place in the external RAM (above 16 KB), so it costs no internal memory; a board with no external RAM falls back to 6 KB. The log says how much internal memory was free before and after the client was opened.
- **The real reason is told:** when the checksum or the signature of a release cannot be read, the panel says it was the connection, the size or the HTTP status (new texts in the eight languages), and "the release carries no checksum" is only said for a release that really has none.
- **The Summary draws every value inside a green frame,** like the green label of a port that reports, in every node panel (one shared style rule and one helper).
- **The help of the panel is brought up to date in the eight languages:** the limit of 30 failed sign-ins per minute in total, the tolerant reading of the saved settings after an update, the update from GitHub and the notice that a release has no image for the board, Bluetooth set-up (the derived PIN and the answer only to the phone that asked), the web modes and the certificate fingerprint, and the clock and its time server.
- **The node announces that it is gone:** the connection to the broker carries a last will that tells the server the node is offline, and the server never counts it as a report.
- **No more aborts on a failed initialisation:** the network, the stored settings and the Ethernet start-up degrade with a log line instead of rebooting in a loop.
- **Fewer data races:** the cached lengths of the firmware slots, the timer that restarts the node and the flag that the restart after an update was scheduled are guarded.
- **Tests:** the header buffer against a simulated redirect of 5 KB, the reasons for a checksum or signature that cannot be read (and that "no checksum" is not one of them), the green frames in the Summary, and the words every help text must contain in the eight languages.

## [0.4.2] - Tolerant settings, global login limit, Bluetooth race, missing board image

- Settings kept in flash are read as far as they can be after an update: unknown members are ignored and a value that cannot be accepted falls back alone, so the node never starts over because of one field.
- The panel login limits the wrong passwords of all sources together to thirty per minute.
- Bluetooth answers go only to the phone that asked; waiting requests are discarded on connect and disconnect.
- A newer release without an image for this board is reported in the panel (8 languages) instead of passing for up to date.

## [0.4.1] - Shared node base update

- Shared base update: a wider login table, slot-sized download limit, stricter JSON text and a set-up code kept in capitals.

## [0.4.0] - Stored passwords follow their host

- A stored password is tied to its host: changing the address of the broker (or of a backup broker slot) without typing a password erases the stored one instead of sending it to the new host, and the panel says under the field that the password has to be typed again. The same host (another port, other letter case) keeps it.
- A switching command whose timestamp is not finite or is beyond what a double holds exactly is refused before it is converted to a whole number.
- The access point bandwidth accepts only 20 or 40 MHz (a value in between was accepted and run as 20); an address in the list of networks that may use the panel is refused when a part has a leading zero, as the address parser of the network settings already did.

## [0.3.9] - Sign-in form for password managers

- The sign-in page is a real form with named fields (`username`, `current-password`), so the browser's or system's password manager offers to save and fill the credentials; the set-up page names its fields the same way for the new password.
- A new tick, "Remember my user name on this device", keeps only the user name in the browser (off by default, forgotten as soon as it is unticked, and the panel works with storage blocked); the password is never stored by the panel.
- A short note under the form, in the eight languages, says that the password is saved only by the browser's own password manager. The existing "keep me signed in" tick is unchanged.

## [0.3.8] - Health report

- Every node publishes a health report about once a minute to armor/health/<node> (the node_health contract): uptime, why it last restarted, free and least free heap, the link and Wi-Fi signal, how many times it connected to the broker, tasks short of stack and the last error it logged.
- The report is built by core/node_health.hpp and main/node_health.cpp, shared by the five nodes through ARMOR-COMMON's firmware base; its decisions are covered by the host tests of tests/test_base.cpp. It has not run on a board.
- The broker link counts its connections for the report.

## [0.3.7] - An optional encrypted link to the broker (TLS)

- New settings mqtt.tls (off by default) and mqtt.ca_pem (one certificate in PEM, at most 2 KB; anything else is refused). With TLS on, the node connects with mqtts://, trusts only that authority and checks that the broker's certificate was made for the address it reached; it waits for its clock first (up to two minutes), because certificates have dates. With the switch off nothing changes: the node talks plain MQTT as before.
- The Broker page of the panel has a switch and a box for the certificate of the installation's own authority, in the eight languages, with the new error texts. The saved backup brokers must be mqtts:// too while the switch is on.
- Host tests of the settings: defaults off, the JSON round trip, line ends from a browser, and the refusal of a text that is not PEM, a chain, a text that is too long and a plain address with TLS on. The handshake has not been run on a board.

## [0.3.6] - A channel made from a current input says that its power is an estimate

- The channels made from the node's own current inputs carry power_estimated: true, so a consumer can show their power as an estimate (apparent power from a current and a nominal voltage) and not add it to measured totals without saying so.

## [0.3.5] - Only the house may use the panel, wrong passwords counted per person, and a panel that works behind the server's proxy

- **The panel answers only the house.** A new setting, *Networks that may use this panel* (`web.admin_sources`), says which addresses may sign in or change anything: empty means the private ranges of a house (10/8, 172.16/12, 192.168/16, link-local, loopback and 100.64/10, where Tailscale lives), otherwise the list of addresses and networks you write (`192.168.1.0/24, 10.66.0.0/24`). Any other address is told `outside_network`, except the public look at the node's identity, so a port opened by mistake on the router does not let the Internet try passwords here. A list that would shut out the person who is saving it is refused (`would_lock_out`).
- **Wrong passwords are counted for the person too**, not only for the address: five wrong passwords for a name slow that name down from any address (and, behind the server's proxy, where every request has the server's address, one mistyped name no longer stops everybody).
- **The panel works behind the server's proxy:** its page, its style, its script, its calls and the firmware upload use relative paths, so the same panel opens at `http://node/` and at `https://house/api/v1/nodes/<id>/panel/` (the Bluetooth and map sockets keep their own paths).
- **The fingerprint of the node's certificate is public:** `GET /api/v1/session` carries `cert_sha256`, which is what the server pins before it opens the panel of an HTTPS node; the panel already shows it in the web card so that it can be compared by hand.
- The new setting, its hint and the two new refusals are in the panel in the eight languages. Tests: 376,272 checks in the host test programs (new ones cover the list of networks, the key of a person and the setting).
- **A login or a set-up must carry the marker of the panel** (`X-Requested-With`), like every request that changes something, so a page of another site cannot sign a person in to an account it chose; the server's own sign-in to a node (update, adoption) sends it.
- **The current password of the account is counted too:** wrong ones in "change my password" are slowed down like those of a login, because a stolen session could repeat them.
- **A user change is checked before it is applied:** a role is no longer changed and then the new password refused.

## [0.3.4] - Long polling periods keep their readings, the central's relay route answers and a broker cannot toggle a load

- **A long period between rounds no longer empties the message.** A reading counted as fresh for ten seconds only, so with a period above ten seconds every reading was already too old when the message was made and the meters showed as *waiting*; it now counts for a whole cycle (plus the time of the round and a margin), and a meter that is unplugged is still dropped by the second message after that. The counter of messages counts on both lines.
- **`POST /api/v1/remote/relay` is served** (it had a handler but no route and answered 404): a central with the node's token can move a relay when there is no broker.
- **A TOGGLE from the broker is refused** as the changelog of 0.2.7 said it was (the broker may deliver a message twice and the relay would end up the wrong way round); ON and OFF are unchanged and the node's own API can still toggle. Shared with the other nodes.
- **The converter is the analog task's while it samples:** a login (which asks for random bytes) can no longer disturb a window of readings and put a false peak in the voltage, the current or the energy; the analog task is watched by the watchdog and runs below the tasks of the network and the relays.
- An exception answered by another meter on the line is no longer taken for the answer of the meter asked.
- A button of the board can be turned off at build time (*BOOT button erases the settings*), for a node in a place anyone can reach.
- HTTP answers 408 and 423 with their own status lines, a user change that could not be written is told as a storage error, and the comments say eight languages.
- **The panel tells every error** the node can answer with in the eight languages (the updater's, the reset's, the relay's and the rest), and a test fails when a new code has no text.
- `secrets/node.conf.example` no longer carries a usable set-up code or the address of a real network.
- The documents say what the node does today: two serial lines, how long a reading counts, the Bluetooth pairing with its passkey, the relays moved by the broker and by the token API, that the analog channels are estimates whose energy restarts with the node, the stop bits of the PZEM-017 (to be tried on the bench) and which board is the reference.
- Shared with the other nodes: Improv over USB on a board with a cable now also tells the node to use the Wi-Fi it was given, the upload by hand is refused while an installation or a copy of the slot runs, and the headers of the signature code name the real generator script.
- The Bluetooth note of the panel no longer calls the pairing *just works*: it says what the pairing asks for and what protects it.
- Tests: 376,195 checks in eleven programs plus the panel texts; new ones cover long periods (11, 30 and 120 seconds), the refusal of a TOGGLE from the broker and the exceptions of other meters.
- Shared with the other nodes (from ARMOR-COMMON's firmware base): the pairing of Bluetooth closes after repeated failures, the random generator keeps away from the converter, a user write is all-or-nothing, a repeated key in a JSON document is refused and four-number firmware versions are understood.

## [0.3.3] - The Bluetooth PIN in the panel

- **Signed firmware:** a node installs from GitHub only a firmware whose signature verifies. Each release carries, next to the image and its SHA-256, an Ed25519 signature of that hash (`<image>.sig`); the node downloads the image, hashes it and installs it only when the hash is the published one and the signature verifies with the public key of the releases, which is in the firmware (the private key never leaves the maintainer's computer). A release without a signature, or with a wrong one, is refused and nothing changes.
- An administrator can still upload a firmware file by hand in the panel, as before: that is the administrator's own act and is the way out if a key ever has to change.
- The panel tells the two new refusals (no signature, bad signature) in the eight languages.
- The verification (SHA-512 and Ed25519, with their constants worked out by a script instead of typed) is tested on a computer against signatures made by another implementation, with every kind of damage to the message, the signature and the key.
- An administrator can read the Bluetooth PIN in the panel (Bluetooth card, *Show the Bluetooth PIN*), without going to the USB console: it is asked of the node only then and forgotten when hidden; new route GET /api/v1/ble-pin, administrators only; the texts are in the eight languages.

## [0.3.2] - A PIN for Bluetooth pairing

- The Zigbee guide lists the radio modules that work with the bridge and names the RF-star RF-BM-2652P4 (TI CC2652P7: twice the memory, Zigbee 3.0, Thread, Matter and Bluetooth 5.3) as the module for the first boards, with its supply, reset, JTAG, antenna and footprint notes; the older CC2652P modules stay supported as before.
- Bluetooth pairing now asks for a 6-digit PIN that the node prints on its USB console next to the setup code; the link is authenticated and nothing is accepted over Bluetooth without it (until now any phone in range could pair without a PIN).
- The Bluetooth note of the panel explains the PIN in all eight languages.

## [0.3.1] - Portuguese in the panel and a warning for the access point and the station at once

- The panel speaks Portuguese, the eighth language, in every page, hint and message of the settings.
- The overview warns when the node's own Wi-Fi network and its connection to your router are on at the same time (they share one radio and one channel), and the Wi-Fi help explains what that costs and when to switch the access point off.

## [0.3.0] - Slot copy, background update check and confirmed image rules

- A firmware slot can be copied to the other one from the panel, and the update of a node waits for the image to be confirmed only after the node has an address or its own access point is reachable, rolling back after five minutes otherwise.
- The station connection that was paused to leave the access point free retries after ten minutes at most instead of waiting forever.
- The firmware check against GitHub runs in the background and the panel asks for its result, so a slow search no longer freezes the panel.
- Saving the settings is serialised, so two browsers saving at once cannot mix their changes.
- Logging out needs the page's own token, which stops another page from logging the panel out.

## [0.2.9] - Copy-log icon and copy of a firmware slot to the other

- **Copy one firmware slot to the other:** next to the switch between ota_0 and ota_1, the Firmware card of the panel has a button that copies the firmware that runs over the other slot (task of its own, with a percentage, the image checked at the end, no restart, no change of the boot slot); `POST /api/v1/ota/copy` starts it and `GET /api/v1/ota/copy` tells how far it is. The slot sizes shown by the status are measured again after a copy or an update.
- **Node panel:** the log of the panel has a small copy icon (two sheets) that puts the whole log on the clipboard and says "Copied" for a moment; the same panel code is shared by all the nodes.

## [0.2.8] - The search on GitHub finds memory for its connection

- Looking for a new version on GitHub no longer fails with connect_failed when the node was short of internal memory (a browser on the HTTPS panel at the same moment): the TLS buffers now live in the external memory, and the search and the download try three times.

## [0.2.7] - Hardening of the web server, the broker link and the sessions

- The web server gives up a request that announces a body and sends nothing (or an upload that stalls) after fifteen seconds, instead of keeping its only thread for ever.
- The restart after an installation from GitHub no longer depends on a browser asking how far it is: a timer of the node watches the installation and restarts it when it is done.
- A "remember me" session is no longer taken for free after thirty minutes when the table fills up, and a session token that starts again replaces the old one instead of living twice.
- On a saved broker that is not the first one, the node tries the first one again every half hour instead of forgetting it until the next restart.
- A TOGGLE from the broker is refused (the broker may deliver a message twice and the relay would end up the wrong way round); ON and OFF are unchanged, and the central with the node's token can still toggle.

## [0.2.6] - No deadlock between the relays and the broker

- **A message is never published while a lock of the node is held:** `mqtt_link::publish()` puts the message in a short queue (48, the oldest dropped first) and a task of its own hands it to the client. Before, a task that held a lock of its module and published could wait for the client's own lock while the client, running the handler of an incoming command, waited for that module lock: both for ever, with nothing to restart the board. The rule "without the broker for N seconds, every relay opens" depends on this.
- **The task watchdog restarts the board:** it panics after 10 s (it only printed before) and the tasks that guard the outputs now report to it.

## [0.2.5] - RS485 with a direction pin, a second serial line and a central that needs no broker

- **A driver-enable pin for an RS485 adapter** (`bus.de`): the PZEM-017 has no TTL side, and an adapter that needs its direction pin driven now has one. The line is put in RS485 half-duplex mode on that pin: raised while the node sends, no echo read back (a request that comes back anyway is still dropped, as before).
- **A second, independent serial line** (`bus2`, UART0: the console is on the USB) with its own RX, TX, driver-enable and speed, and a `line` (1 or 2) on every meter, so that PZEM-004T meters (TTL) and PZEM-017 meters (RS485) work together. An address only has to be its own on its line; the round time is the first line's. A line that cannot be opened leaves the other one and the analog inputs working. The panel's *Meters* page has the second line's card, the driver-enable pin and each meter's line.
- **A direct, authenticated HTTP API for a central** that has no broker to rely on (off by default; `remote.http` and a token the panel can generate and never shows again): `GET /api/v1/remote/state` reads the node (its relays and the last message of the node) and `POST /api/v1/remote/relay` {"relay":"name","action":"on|off|toggle"} moves one relay. The token travels as `Authorization: Bearer <token>`, is compared without leaking where it differs, must be at least 20 characters, and a wrong, missing or unset token answers 401 without saying which. Tested on a computer (`core/central_link.hpp`); the routes have never answered on a board.
- **Waits that grow between tries.** A Wi-Fi network that does not answer is tried again after 1 s, then 2, 4, 8... up to 30 s (a little scatter on every wait, so that many nodes that lost the same router do not all knock together), and the broker after 1 s growing to 60 s; a try that works starts the schedule over. Before, every retry was a fixed 3 s (Wi-Fi) or the client's fixed 10 s (broker). The schedule is `core/backoff.hpp`, tested on a computer.
- **Improv Wi-Fi over the USB cable.** A web page that speaks the Improv standard (ESP Web Tools) can give the node its Wi-Fi network through the same USB socket the log comes out of: the node answers its state, identifies itself, describes the device and takes the SSID and password (checked and stored through the same settings document the panel and the Bluetooth set-up use), then restarts to join. Whatever else is on the line is ignored and a packet is only acted upon whole and with a right checksum. The packets are `core/improv.hpp` (tested on a computer); the USB side has never run on a board.
- **The stack each task has left**, in the status (`tasks`: the least room ever left, smallest first, with a `low` flag under 512 bytes) and as a warning in the log, once per task, before a near overflow becomes a crash. `core/task_health.hpp` (tested on a computer) and `main/task_health.cpp` (FreeRTOS' trace facility, switched on in the defaults).
- **Tests:** the second line in the settings and at work (two stand-in lines with the same address on both), the token and the relay request, the schedule of retries, the Improv packets and the stack report; the panel in a real browser (51 checks).

## [0.2.4] - Every node can update itself from GitHub

- **The node can look for a newer firmware on GitHub and install it** (*Firmware and log -> Check GitHub for a new version*), next to - never instead of - the upload of a file: it asks the repository's latest release, offers it only when it is newer and the release carries the SHA-256 of the image, downloads **the image built for this board** (`armor_electrical-<board>.bin`) straight into the other firmware slot with a progress bar, and installs it only when the hash matches; then it restarts into it. Administrators only; it needs the node to reach the Internet. The code is the one the radar node already had, now shared by every node (`main/github_update.*`, `core/semver.hpp`, `core/release_assets.hpp` in ARMOR-COMMON's firmware base).
- **The panel and its tests:** the *Firmware and log* page has the card in the seven languages, the stand-in node (`tools/panel_mock.mjs`) answers the three routes (`GET /api/v1/ota/check`, `POST /api/v1/ota/install`, `GET /api/v1/ota/progress`), and the host tests check the comparison of versions and, for a release with and without an image per board, that a board never picks an image that is not its own.
- **The base board's pin constants moved to their own file** (`core/base_board.hpp`) so that `core/board_s3.hpp` stays identical in every node.

## [0.2.3] - The relays as devices of the house: the server can switch them

- **A relay is a device of the device layer.** With the new setting `remote.relays` (off by default) every enabled relay publishes `armor/device/<node>/<relay>/state` (`{"on":true}`, when it changes and every half minute) with an `availability` message, and obeys `armor/device/<node>/<relay>/set` with `ON`, `OFF` or `TOGGLE` - the convention the radar node already uses for the pins its panel maps. In Studio the relay is added in *Devices* with the connection **ARMOR node** and the name `<node>/<relay>`; the server then switches it with its own rules (a risk that asks first, only an administrator for the critical ones). Anything else in a command (a number, a sentence, a pulse) is ignored and logged.
- **Three independent things must agree before a relay moves by a command:** the node's setting `remote.relays`, the broker's access list (`mqtt_identity.sh electrical-relays <node> on` in ARMOR-DEVOPS, off by default) and a device the operator created in the server. The panel keeps working as before.
- **Fall back to open.** `remote.link_timeout_s` (0, never, or at least 10): with the broker out of reach for that long, every closed relay opens by itself, once per loss.
- **A node can subscribe to the broker.** `mqtt_link::subscribe(filter, handler, on_connected)` subscribes again on every reconnection and hands each complete message that matches (the MQTT rules for `+` and `#`, `core/mqtt_topic.hpp`) to its handler; a message in pieces is dropped.
- **The panel** has a card on *Inputs and outputs* with the setting, the fall back time and how to add the devices in Studio (seven languages); the settings are checked (it needs a broker; the time is 0 or at least 10 seconds).
- **Tests:** the command words, the topics and the filter, the rules of `+` and `#`, finding a relay by name, the link watch and the fall back, and the settings and their stored form (477 checks on the Wi-Fi profile, 431 on the Ethernet one); the panel's browser test passes 43 of 43.

## [0.2.2] - A second client for the Zigbee radio: an alarm panel that takes over while the server is away

- **A fallback client for the Zigbee radio.** Besides the server that runs Zigbee2MQTT (the primary, `zigbee.allowed_client`), the bridge can name a second address (`zigbee.fallback_client`, for example an alarm panel). The fallback is accepted only while the primary is not connected and has been away for `zigbee.fallback_after_s` seconds (30 by default, 5 to 600); the primary may always connect and takes the radio back from the fallback. Any other address is still refused. The node still interprets nothing: what the fallback says to the radio is its own business. The rules (`Arbiter` in `core/zigbee_bridge.hpp`) are tested on a computer: the wait, the primary's priority, the fallback reconnecting, and the clock of the absence restarting only when the primary leaves.
- **The panel** has the two new settings on the *Zigbee radio* page and shows which client holds the radio (the primary, or the fallback while the server is away), in the seven languages; the status carries `role` and `takeovers`.

## [0.2.1] - The base board: a Zigbee radio, relay outputs and analog inputs

- **A Zigbee radio, lent to Zigbee2MQTT.** The base board carries a Zigbee coordinator module on its own serial line (UART2). The node hands that line over TCP, byte for byte, to **one client** - Zigbee2MQTT on the server - and only to the address named in the settings (`zigbee.allowed_client`, required while the bridge is on); a connection from any other address is closed at once and counted, and a second one from the allowed address replaces the first. The radio's reset and boot-loader lines are driven open-drain (low, or let go) from the panel's two buttons, to restart the radio or to give it a firmware through the bridge. The rules (who may connect, the order and the pauses of the reset) are in `core/zigbee_bridge.hpp`, tested on a computer; `docs/ZIGBEE.md` explains the Zigbee2MQTT lines and how the radio gets its firmware, and lists what is not yet verified on a module.
- **Up to eight relay outputs.** Each has a name, a label, a pin and whether it closes with the pin low. An administrator closes or opens it from the panel (`POST /api/v1/relays/<n>`); **every relay starts open** when the node starts, and the level of a pin is set before the pin becomes an output, so a relay never sees a pulse of the wrong level. They are plain relays closed from the panel: the source-transfer rules of `core/interlock.hpp` are still not linked into the firmware.
- **Up to eight analog inputs**, read by ADC1 with the chip's calibration: a voltage (through a divider) or a current (from a clamp or a Hall sensor), as an average (DC) or an effective value (AC), with a scale, a zero offset, a noise floor and, for a current, an optional nominal voltage that gives a power and an energy. Each becomes a channel of the node's message after the meters', with only what it measures, and what leaves is kept inside the contract's ranges (a voltage is never negative). A node with only analog inputs and no meter now publishes too.
- **Two new panel pages**, in the seven languages: **Zigbee radio** (the settings, the bridge's state and counters, the reset and boot-loader buttons, and the lines for Zigbee2MQTT's `configuration.yaml`) and **Inputs and outputs** (the relays with their live state and buttons, and the analog inputs with what the pin reads). Their help topics, tooltips and error texts are in the seven languages too.
- **The settings are checked before they are stored:** the radio's pins, a relay's pin and an input's pin may not be reserved by the board, shared with the meters' line or with each other; an analog input must be on an ADC1 pin (GPIO 1 to 10); names are unique among the meters and the inputs; the allowed address must be a usable unicast address; the meters and the inputs together may not pass the sixteen channels one message holds. A document from before the base board loads as it was, with all of it off.
- **The board profile** carries the defaults: on the Ethernet module the radio's control lines are on GPIO 43 and 44 (the chip's ROM prints on those pins at every reset, so no relay goes there), relays on 38 to 42, 47, 48 and 21, and analog inputs on 1, 2, 4, 5, 6 and 7. `docs/BASE_BOARD.md` is the whole proposal for the board that carries the ESP32-S3 module, with the module's pins, the reasons and a checklist for the first power-up.
- **Documents:** `docs/ZIGBEE.md` and `docs/BASE_BOARD.md` are new; the firmware, hardware, design and safety pages and the README (in the seven languages) say that the firmware no longer only reads. Nothing here has run on a board.
- **Tests:** a new host test file covers the settings, the relay bank, the analog conversions and channels, the bridge's rules and the stored document (396 checks on the Wi-Fi profile, 350 on the Ethernet one); the node's loop is tested with and without meters and analog inputs; the messages with analog channels are accepted by ARMOR-COMMON's contract. The panel's stand-in node (`tools/panel_mock.mjs`) answers the new routes, its settings were brought up to date (clock, backup networks), and the browser test passes 41 of 41 checks on both boards.

## [0.2.0] - No silence without a clock, clean RS485 readings and a login over HTTP after one over HTTPS

- **An RS485 adapter that hears its own request no longer spoils the readings.** The echo of the request that comes back before the answer, and stray bytes in front of it, are dropped before the answer is read (they used to make every reading "wrong length").
- **A node without a clock no longer falls silent.** It used to drop everything it read until a time server answered, so a node on a network without internet, or one that restarted after a power cut with the provider down, said nothing at all. It now publishes with the time since it started, and ARMOR-SERVER stamps such a message with the moment it receives it; as soon as the clock is set it sends real dates again.
- **The broker link no longer races with itself** when the node moves to another saved broker: the client is replaced under a lock and the old one is stopped outside it, so a message being published at that moment can no longer use a client that is being destroyed.
- **The panel's help** (*Firmware and log*) describes the firmware slots and their switch, the copy of the log, in the seven languages.
- **The node says what kind it is.** The public session answer (`/api/v1/session`) now carries `kind` (`radar`, `solar`, `electrical` or `hmi`) next to the node's id, version and board, so Studio's search for nodes in the network can tell a radar node from a solar one before it is added, even when its panel title cannot be read.
- **Copy the log** (*Firmware and log -> Log*): a button copies everything the log shows to the clipboard, in the seven languages. It also works when the panel is opened over plain HTTP, where the browser's own clipboard is not available, through a fallback.
- **A login over HTTP works after one over HTTPS.** The session cookie of the page served over HTTPS now has its own name (`armor_session_tls`); with one shared name, the browser kept the "Secure" cookie of the HTTPS login and refused to let a plain-HTTP page replace it, so the login over HTTP looked as if it did nothing (it worked in a private window).

## [0.1.9] - Switch between the two firmware slots from the panel

- **Firmware slots in the panel** (*Firmware and log -> Update*): a new card shows the two application slots (ota_0 and ota_1) with the version each one holds and which one runs, and a button boots the other one at the next restart - the way back to the version that ran before an update, or forward to the one just installed. It asks for confirmation, needs an administrator, refuses an empty slot or a firmware of another project, and the settings are kept. The same card exists in the radar, solar, electrical and touch-panel nodes, in the seven languages (`POST /api/v1/ota/switch`).

## [0.1.8] - The log says when the readings cannot be published

- When the meters produce a message and the broker link has not been given to them, the log now says so once (*the readings are not being published*) instead of dropping them without a word.


## [0.1.7] - About and Help pages, date and time, hints everywhere and a node that can always be reached

- **"Keep me signed in on this browser"** at login: unchecked, nothing changes (30 minutes idle still signs out); checked, the session survives closing the browser and lasts 30 days of actual use.
- **About:** the node's own identity, firmware version, author and licence. **Help:** a tabbed page explaining each part of the menu in plain language, in all seven languages.
- **Real bug (found on ARMOR-NODE-RADAR, fixed here too):** saving only ever added the document's backup Wi-Fi networks or brokers to the ones already stored, never replacing the list - so removing one and saving brought it straight back. Saving now replaces the list exactly as sent.
- **Date and time:** a new *Date and time* card on the Overview page shows the node's local time and where it comes from (time server, set by hand, or not set yet). The Network page has a new clock card: the time zone (a list of common zones, with summer time handled by itself), the time server on or off, and, with the server off, a button that sets the node's clock from the browser. The clock now starts by itself as soon as the node has an address - before, it only started together with the broker connection, so a node with no broker never had a time. The time server moved out of the broker settings into a `time` section of the settings file; older files that still carry `mqtt.ntp` load as before.
- **Flash memory:** a new card on the Overview page with the flash size, how much the partitions reserve, what is left unassigned and, for each of the two firmware slots, how much of it the image uses, how much is free, which version it holds and which one is running or boots next.
- **A hint on everything:** pausing the pointer over a field, a button or a menu entry now shows a short explanation in the panel's language (all seven).
- **"Load a configuration file"** now lights up under the pointer like the other buttons.
- **Real bug, found on a bench:** a backup Wi-Fi network or broker lost its password the next time the settings were saved, because the form never holds a stored password and an entry that arrived without one replaced the stored one with an empty password. An entry sent without a password now keeps the one it had (same network name; same user on the same slot or address); a different name starts empty. A secured network tried with an empty password answers "no network with compatible security"; that reason is now shown as a wrong password instead of an anonymous failure.
- **Real bug, found on a bench:** the choice of language made in the panel was never written to the node's settings, so the exported file said English while the panel was in Spanish. Choosing a language now stores it at once, with no restart.
- **Real bug, found on a bench:** the node's rescue network disappeared right after signing in to the panel through it. While the node kept looking for the Wi-Fi network it could not find, every attempt scanned all channels, and the access point shares the radio, so the phone lost the network. While someone is connected to the rescue network the node now pauses those attempts and resumes them ten seconds after the last person leaves.
- **Real bug, found on a bench:** after the first set-up by Wi-Fi the node's own network was never seen again. The set-up code was erased the moment the administrator was created, and that code is the password of the node's own and rescue networks, which could then not start. The code is now always kept (the one derived from the fleet secret, the one built into the image, or a random one stored in flash so it is the same at every start), and the set-up screen accepts a Wi-Fi network for the node to join on every board, also on those with a cable.
- Code only in this release - there is no board of this kind to flash it on yet.

## [0.1.6] - Chip, flash, PSRAM and bootloader version on the Overview page

- **A new "Hardware" card:** the chip and its revision, how many cores, the flash and PSRAM sizes, and the IDF version of both the running firmware and the bootloader (not the same thing - a mismatch there usually means the wrong board file was built). Read straight from the chip and the bootloader's own descriptor, not stored anywhere. Needed `spi_flash` added to the component's own dependencies; built clean with the real toolchain.

## [0.1.5] - An eye on the login and set-up passwords

- **Sign-in, the admin password and the Wi-Fi password at set-up** now have an eye button that shows what was typed - the one place a mistyped password locks someone out with no other field to check it against.

## [0.1.4] - Download and load a whole configuration

- **An admin can now download this node's whole configuration** (Network page, secrets included) as a .json file - the same document the flash keeps - and load one back into the form before saving. Built for setting up a batch of identical boards from a single bench node instead of retyping Wi-Fi, broker and the rest by hand. The node's own identity (its node ID) is never overwritten by an import: every board keeps its own. `GET /api/v1/config/export` is a new, admin-only route; loading a file changes nothing until the existing Save button is pressed.

## [0.1.3] - A periodic restart the panel can turn on

- **A new System setting:** "do not apply" or every 1, 2, 3, 4, 6, 12, 24 or 48 hours. It is the same clean restart as every other one (Wi-Fi told it is leaving before the radio powers down), just timed instead of triggered by a save or a firmware update - for a board nobody is going to touch for weeks. Settings-schema change only (`system.auto_restart_hours`, 0 by default): a node left at "do not apply" behaves exactly as before.

## [0.1.2] - Backup Wi-Fi networks and backup brokers

- **Up to 3 backup Wi-Fi networks and 2 backup brokers**, in the panel's Wi-Fi and Broker pages: tried in order, the same way a phone or laptop remembers more than one network, only after the one above has failed to connect for a while - never while it still works. Settings-schema change only (`sta.backup[]`, `mqtt.backup[]`, both empty by default): a node with none configured behaves exactly as before.

## [0.1.1] - A proper goodbye to the access point before restarting

- **The node never told the access point it was leaving before a restart:** `esp_restart()` just cuts the radio, with no deauthentication frame sent; some access points get stuck holding the old association and need restarting themselves before the node can rejoin. It now calls `esp_wifi_disconnect()` and gives it a moment before restarting, on every restart path (the panel, a firmware update, the factory reset held on BOOT).
- **The "Restarting..." screen never appeared after a firmware update:** `S.rebooting = true` was set without calling `render()` on that one path - the panel just sat on the old screen until the auto-reload kicked in on its own six seconds later. Now it shows immediately.
- **The default HTTP header limit (512 bytes) was too small for a real browser:** a session cookie plus a modern browser's own request headers can exceed it, which the panel refused outright - a blank page saying "Header fields are too long". Raised to 2048 bytes.

## [0.1.0] - The node finder can tell this is an electrical node

- **The panel's own title now says what it is** ("A.R.M.O.R. electrical" instead of a generic "A.R.M.O.R. node"). ARMOR-STUDIO's "find nodes on the network" reads this when it probes a candidate, so the Electrical menu no longer lists a radar or a solar node found on the network.
- Built with ESP-IDF 5.5.5.

## [0.0.9] - A login that actually leaves you signed in

- **The session cookie was garbage:** it was built in a function's own local variable, and the HTTP server only keeps a pointer to a header's text, not a copy of it; by the time the response was really sent, that memory had already been reused for something else. The login or the first-time set-up answered "ok", but no browser ever kept a real session - re-entering the panel always looked like a fresh sign-in. The cookie is now kept alive until the response goes out.
- Built with ESP-IDF 5.5.5.

## [0.0.8] - Saving the settings over Bluetooth no longer restarts the node

- **Bluetooth task stack:** the task that serves the Bluetooth channel (`ble-worker`) ran out of stack while saving a Wi-Fi network with a fixed address, and the node restarted in the middle of the set-up (the app said the connection was lost). Its stack is now 16 KB instead of 8 KB.
- **Bluetooth is on at every start while there is no address:** a node set up with a cable that is not plugged in, or whose Wi-Fi was not joined, did not advertise at all and could not be found by the app; it now advertises at every start and stops a couple of minutes after it has an address.
- Built with ESP-IDF 5.5.5.

## [0.0.7] - A node that has just been set up can always be reached

- **A rescue access point.** A node that is set up (it has a user) but has no address 90 seconds after it starts - no cable, no Wi-Fi network it can join, no access point of its own - opens the set-up Wi-Fi `ARMOR-SETUP-xxxxxx` again, protected with the set-up code. Before, it closed its set-up Wi-Fi when the first administrator was created and vanished.
- **Why it did not join the Wi-Fi.** The `hello` of the Bluetooth channel and the panel's status carry `sta_error` (`network_not_found`, `wrong_password` or `failed`).
- **Bluetooth stays on while there is no address.** A node set up to join a Wi-Fi network keeps advertising until it has an address, and stops two minutes after it has one, so the app can come back and read the outcome.
- **A fixed address on the Wi-Fi too.** DHCP or a fixed address is valid whichever connection the node uses (it was only honoured on the cable); the panel offers it for both.
- Same change as ARMOR-NODE-RADAR 0.3.2; built with ESP-IDF 5.5.5.

## [0.0.6] - A board that boots

- **Boot loop fixed (shared firmware base):** generating the TLS certificate overflowed the main task's stack on the first boot of a board; the buffer is on the heap and the stack is 16 KB. Both images (Wi-Fi and Ethernet) build.

## [0.0.5]

- A GitHub Actions CI baseline (`.github/workflows/ci.yml`): validates the manifest, the version, CHANGELOG.md's heading, the seven README translations' structure and its own local Markdown links, then runs this project's real build/test through `tools/armor_project_tool.py build-test .` (vendored from ARMOR-COMMON, alongside `tools/armor_ci_validate.py` and `tools/_armor_readme_parity.py`, which do the manifest/docs checking).

## [0.0.4] - The commands to a switch, tested and not linked

- **`core/switch_set.hpp`:** the layer between a message and the transfer controller. It reads a command of ARMOR-COMMON's new `electrical_command` schema strictly (`arm`, `close_a`, `close_b`, `open`, `acknowledge`), refuses what it should (`disabled`, `fault`, `not_armed`, `not_confirmed_open`, `unknown_switch`, `bad_token`, `not_supported`) and answers with an `electrical_result`. Closing is two steps: an accepted `arm` gives a one-time 64-bit token and a close must carry it (a wrong token withdraws the arm; the token is spent by the first close); `open` needs neither and always works. The state message can carry `switches` (`SwitchSet::switches_json`, `message_json` takes the array).
- `TransferController::disarm()` (withdraws an unused arm; never moves anything).
- `tests/test_switch_set.cpp` (about 240,000 checks): the reader against the shared vectors, the two-step close and its replays, every refusal, a welded contactor, the state message, and 40 rounds of random commands and noise against contactors that weld and stick; a mutation that skips the token check is caught. `tests/emit_samples.cpp` prints states, commands and answers and `check_samples.py` has ARMOR-COMMON validate them (and that an answer answers a command that was sent).
- **Not linked into the firmware:** no image creates a `SwitchSet`, the state message still says `switching_enabled: false` and has no `switches`. Nothing here has driven a contactor.

## [0.0.3] - Configuration from a phone over Bluetooth, and the meters loop tested

- **Bluetooth Low Energy (NimBLE), the same channel as the other nodes:** a phone running the ARMOR app finds the node as `ARMOR-XXXXXX` and sets up its name, Wi-Fi station, address, broker and the rest, with the same set-up code and the same users as the panel (`docs/BLE_PROVISIONING.md`). New setting `ble.mode` (`setup` by default, `always`, `off`) in the panel's Network page, in seven languages. 68 host checks of the framing, the requests, the access rules and the setting.
- **What the node does on every turn of its loop is now tested on a computer** (`core/meter_runner.hpp`, 62 checks): the firmware's task only opens the UART and gives it the clock. A stand-in line plays the meters: one that reads, a DC one, one that does not answer, one with a bad CRC, another address or a refusal, replies in pieces, replies that come late, a line that will not send, sixteen meters, the message's clock and the polling period.
- **A fix the tests found:** a meter that worked and then stopped answering was shown as *waiting* for ever; it is now *silent* (or *garbled*), with the reason, and it leaves the message after ten seconds as before.
- **The panel's rows** no longer stretch to the tallest field of a row (the same one-line change in the three node projects, kept once in ARMOR-COMMON's `firmware_base`).
- **The panel** was exercised in a real browser (headless Edge) against `tools/panel_mock.mjs`, a stand-in node, on both board profiles: set-up, login, the Meters and Readings pages, saving with a refused and a corrected meter, the Bluetooth setting, every page in the seven languages, the width of a phone. The texts of the solar node that this panel no longer uses were removed.
- **Not done:** the radio side has never run on a board and no phone has talked to it; nothing has run on a board.

## [0.0.2] - The firmware of the electrical node

- **The firmware,** forked from the solar node's and reduced to what a node of meters needs: the settings stored in flash (`core/electrical_config.hpp`), **one serial line** (a hardware UART, 9600 baud by default) for up to **sixteen meters** (PZEM-004T v3 AC or PZEM-017 DC, each with its channel, name, kind and Modbus address), the rounds that ask them one at a time, and the message published on `armor/electrical/<node>/state` (QoS 0, not retained). It **only reads**: no request that writes to a meter exists, no output pin is driven, and the rules for switching are not linked into it.
- **The panel** is the other nodes' (set-up with the code on the USB console, users, Wi-Fi station and access point, broker, update over the air with rollback, log, HTTPS) with two pages of its own, **Meters** (the line and each meter, with its state, its counters and a hint for the usual causes of silence) and **Readings** (the last message, channel by channel), in seven languages.
- **Two boards, one code base:** the ESP32-S3-WROOM-1 N16R8 on Wi-Fi (`s3-wifi`) and the Waveshare ESP32-S3-ETH on its cable (`s3-eth`); the universal images build in the ESP-IDF 5.4.2 container without warnings.
- **Tests:** 71 checks of the settings (defaults, the meters' channels and addresses, the pins of the line, the stored document and what the panel may send) on top of the 53 and 135,736 of 0.0.1.
- **Not done:** running on a board, any meter or contactor connected, any measurement of a real installation, any switching.

## [0.0.1] - The core of the electrical node

- **Reading the meters.** The frames of the Peacefair **PZEM-004T v3** (AC) and **PZEM-017** (DC) over Modbus RTU: the CRC-16, the request that reads the input registers and the decoding of the reply (voltage, current, power, energy, frequency, power factor, alarm). Only the read request is built; the requests that write to a meter (its address, its thresholds, the reset of its energy counter) are not built anywhere. A reply is refused when its CRC, address, function or length do not fit, when it is an exception, or when it holds a value no real meter could give.
- **The bus.** A line with several meters is asked one at a time, in order, with a reply timeout; the last good reading of each is kept, a meter that goes silent is counted and its old reading is not published after ten seconds.
- **The message.** `armor/electrical/{node}/state` (kind `electrical`, one entry per channel: AC or DC, voltage, current, power, energy, and for AC the frequency and the power factor; the state of a switch as the node sees it; an alarm), which the shared contract of ARMOR-COMMON accepts. It carries a state and never a command.
- **The rules for switching**, kept apart from any hardware: a controller for the transfer between two sources that never commands both, needs the switching allowed, the node armed just before, both contactors confirmed open for the whole dead time and a fault-free state, treats a contactor that does not show what it was told as a fault that stays until it is acknowledged with both confirmed open, and always opens at once when asked. **Switching is off by default and nothing drives any hardware.**
- **Tests:** 53 checks of the meters and 135,736 of the switching rules (scripted scenarios and random steps with contactors that weld, stick and fall out), and the messages the node makes are checked against ARMOR-COMMON.
- **Not done:** the firmware of the node, every piece of hardware, any measurement of a real installation, any switching.
