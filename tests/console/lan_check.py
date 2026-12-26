#!/usr/bin/env python3
"""
Name:        lan_check.py
Description: MULTIPLAYER's checks: LAN games of two or three console headless runs on this computer, in real time, through
             a network this script makes worse on purpose, each with what every device must end with
Version:     0.1.0
Created:     25-12-2026
Modified:    25-12-2026
Author:      Sebastian Toyos

license:BSD-3-Clause

Usage: py tests/console/lan_check.py [case ...] [--exe FILE] [--assets FILE] [--out DIR] [--jobs N] [--list]

Each case has beacon ports of its own (--lan-port), so that several run at once. Where a case asks for a network (delay,
jitter, loss, a device unheard for a while), the devices do not reach each other: each guest hears the host's room
through a relay here, which holds, loses or stops its datagrams (class Network). The devices' logs (--lan-name's), their
states' hashes and their actions stay in the output folder, a folder a case.

The frames both devices wrote are compared one by one: a game in lockstep has every one the same, or it has failed.
"""
import argparse
import heapq
import struct
import os
import random
import re
import select
import socket
import subprocess
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent

FRAMES_HEADER = 6       # arcade-lan's datagrams: the game's letters, the protocol, the version, then the kind
PACKET_BEACON = 1
PACKET_FRAMES = 8

# The title's menu, on MULTIPLAYER, its third line; then HOST or JOIN
MENU = ["700 start 4", "740 down", "760 down", "800 accept"]
HOST = MENU + ["850 accept"]
JOIN = MENU + ["840 down", "870 accept", "1150 accept"]
START = 1500            # the frame the host's START is pressed at (seconds after the last JOIN: the programs of a busy
                        # computer do not start together)
PLAY = START + 90       # and the players' controls from here on

LOCK = threading.Lock()


class Network(threading.Thread):
    """The guests' way to the host: its beacon handed to each guest's own beacon port, their datagrams to the host and
    back, late, lost or stopped. The host sees each guest at an address of the relay's, and each guest the host"""

    def __init__(self, host_port, guest_ports, delay=0.0, jitter=0.0, loss=0.0, silences=(), seed=1):
        super().__init__(daemon=True)
        self.delay, self.jitter, self.loss = delay, jitter, loss
        self.silences = silences        # (guest, from, to): seconds of the game a guest's datagrams stop, both ways
        self.random = random.Random(seed)
        self.beacons = self.open(host_port)
        self.guest_ports = guest_ports
        self.to_guest = [self.open(0) for _ in guest_ports]
        self.to_host = [self.open(0) for _ in guest_ports]
        self.guest_at = [None] * len(guest_ports)
        self.host_at = None
        self.game_from = self.last_at = None        # the game's first and last frames sent
        self.late = []                  # (when, order, socket, address, bytes)
        self.order = 0
        self.passed = self.dropped = 0
        self.going = True

    @staticmethod
    def open(port):
        made = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        made.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        made.bind(("127.0.0.1", port))
        made.setblocking(False)
        return made

    def silent(self, guest, now):
        if self.game_from is None:
            return False
        at = now - self.game_from
        return any(who == guest and begin <= at < end for who, begin, end in self.silences)

    def pass_on(self, guest, through, address, data, now):
        if self.silent(guest, now) or self.random.random() * 100.0 < self.loss:
            self.dropped += 1
            return
        self.passed += 1
        self.order += 1
        when = now + self.delay + self.random.random() * self.jitter
        heapq.heappush(self.late, (when, self.order, through, address, data))

    def run(self):
        sockets = [self.beacons] + self.to_guest + self.to_host
        while self.going:
            wait = 0.05 if not self.late else max(0.0, min(0.05, self.late[0][0] - time.perf_counter()))
            ready = select.select(sockets, [], [], wait)[0]
            now = time.perf_counter()
            for each in ready:
                while True:
                    try:
                        data, sender = each.recvfrom(2048)
                    except BlockingIOError:
                        break
                    except ConnectionResetError:    # (Windows: an earlier datagram found no one)
                        continue
                    if each is self.beacons:
                        if len(data) > FRAMES_HEADER and data[FRAMES_HEADER] == PACKET_BEACON:
                            self.host_at = sender
                            for guest, port in enumerate(self.guest_ports):
                                self.pass_on(guest, self.to_guest[guest], ("127.0.0.1", port), data, now)
                    elif each in self.to_guest:
                        guest = self.to_guest.index(each)
                        self.guest_at[guest] = sender
                        if self.host_at:
                            self.pass_on(guest, self.to_host[guest], self.host_at, data, now)
                    else:
                        guest = self.to_host.index(each)
                        if len(data) > FRAMES_HEADER and data[FRAMES_HEADER] == PACKET_FRAMES:
                            self.game_from = self.game_from or now
                            self.last_at = now
                        if self.guest_at[guest]:
                            self.pass_on(guest, self.to_guest[guest], self.guest_at[guest], data, now)
            now = time.perf_counter()
            while self.late and self.late[0][0] <= now:
                _, _, through, address, data = heapq.heappop(self.late)
                try:
                    through.sendto(data, address)
                except OSError:
                    pass
        for each in sockets:
            each.close()


def play(seed, frames, begin=PLAY):
    """A player's controls until 'frames': START and the button until everyone is in the game, then rolls and jumps at
    random"""
    pick = random.Random(seed)
    lines, at = [], begin
    for frame in range(begin, min(frames, begin + 900), 45):
        lines.append(f"{frame + pick.randrange(20)} {'start' if frame % 2 else 'jump'} 3")
    while at < frames and len(lines) < 900:
        held = pick.randrange(5, 40)
        lines.append(f"{at} {pick.choice(['left', 'right', 'up', 'down', 'right', 'up'])} {held}")
        if pick.random() < 0.3:
            lines.append(f"{at + pick.randrange(held)} jump 3")
        at += held
    return lines


class Device:
    def __init__(self, name, actions, frames, options=(), until=None, environment=None):
        self.name, self.actions, self.frames, self.options = name, actions, frames, list(options)
        self.environment = environment or {}
        self.before = None       # a function of the case's folder and the options: a file of its own to begin with
        self.until = until        # a function of the devices started: its text needed to begin (a room's code)


class Result:
    def __init__(self, folder, device):
        self.name = device.name
        self.log = (folder / f"{device.name}.log").read_text(errors="replace")
        self.states = re.findall(r"^lan +[0-9.]+ frame [0-9]+: (.*)$", self.log, re.MULTILINE)
        self.hashes = {}
        path = folder / f"{device.name}.hashes"
        game = 0        # (its hashes by game and frame: a second game begins at frame 0 again)
        for line in path.read_text().splitlines() if path.exists() else []:
            fields = line.split()
            if len(fields) == 2 and len(fields[1]) == 16:
                if (game, int(fields[0])) in self.hashes:
                    game += 1
                self.hashes[(game, int(fields[0]))] = fields[1]

    def saw(self, pattern):
        return any(re.search(pattern, state) for state in self.states)

    @property
    def frames(self):
        return len(self.hashes)

    @property
    def last(self):
        return self.states[-1] if self.states else ""


class Run:
    """What a case's check looks at: each device's result by name, and what it says of them"""

    def __init__(self, results, codes, seconds, network):
        self.results, self.codes, self.seconds, self.network = results, codes, seconds, network
        self.said, self.failed = [], []

    def __getitem__(self, name):
        return self.results[name]

    def expect(self, right, what):
        (self.said if right else self.failed).append(what)

    def same(self, first, second, least, until=None):
        """Every frame both have (before 'until') with the same state, at least 'least' of them"""
        one, other = self.results[first].hashes, self.results[second].hashes
        both = [frame for frame in sorted(set(one) & set(other)) if until is None or frame[1] < until]
        parted = next((frame for frame in both if one[frame] != other[frame]), None)
        self.expect(parted is None and len(both) >= least,
                    f"{first} and {second}: {len(both)} frames" + (" the same" if parted is None
                                                                    else f", parted at frame {parted[1]}"))


def run_case(name, make, check, options, ports, setting):
    """Runs a case's devices to their ends; the lines that say how it went and whether it is right"""
    folder = options.out / name
    folder.mkdir(parents=True, exist_ok=True)
    for old in folder.iterdir():
        if old.is_file():
            old.unlink()
    devices = make()
    network = None
    port_of = [ports] * len(devices)
    if setting is not None:
        port_of = [ports + 4 * index for index in range(len(devices))]
        network = Network(ports, port_of[1:], **setting)
        network.start()
    started, processes = time.perf_counter(), []
    for index, device in enumerate(devices):
        if device.before:
            device.before(folder, options)
        if device.until:
            device.actions = device.until(folder)
        (folder / f"{device.name}.actions").write_text("\n".join(device.actions) + "\n")
        command = [str(options.exe), "--assets", str(options.assets), "--pace", "--frames", str(device.frames), "--actions",
                   str(folder / f"{device.name}.actions"), "--lan-name", device.name, "--lan-port", str(port_of[index]),
                   "--lan-hashes", str(folder / f"{device.name}.hashes")]
        given = list(device.options)
        if "--assets" in given:
            at = given.index("--assets")
            command[2] = given[at + 1]
            del given[at:at + 2]
        with open(folder / f"{device.name}.log", "w") as log:
            processes.append(subprocess.Popen(command + given, stdout=log, stderr=log, cwd=folder,
                                              env={**os.environ, **device.environment}))
    codes = []
    for process, device in zip(processes, devices):
        try:
            codes.append(process.wait(timeout=device.frames / 60.0 + 90.0))
        except subprocess.TimeoutExpired:
            process.kill()
            codes.append("hung")
    if network:
        network.going = False
        network.join()
    run = Run({device.name: Result(folder, device) for device in devices}, codes, time.perf_counter() - started, network)
    for device, code in zip(devices, codes):
        if code != 0:
            run.expect(False, f"{device.name} ended with {code}")
    check(run)
    with LOCK:
        print(f"{'FAIL' if run.failed else 'ok  '}  {name} ({run.seconds:.0f} s)")
        if network and network.game_from:
            print(f"        the network: {network.passed} datagrams passed, {network.dropped} dropped; the game at"
                  f" {max(each.frames for each in run.results.values()) / (network.last_at - network.game_from):.1f}"
                  f" frames a second")
        for text in run.failed:
            print(f"        WRONG: {text}")
        for text in run.said:
            print(f"        {text}")
        sys.stdout.flush()
    return not run.failed


# ---- the cases ----

# (the host's program ends first: what its log says of the others is of the game; a guest's ends with the host unheard)
FRAMES = PLAY + 2600
AFTER = 200
CASES = {}


def case(name, network=None):
    """A case: its devices ('make'), then its check ('make' returns both)"""
    def add(function):
        CASES[name] = (function, network)
        return function
    return add


def two(host_options=(), guest_options=(), frames=FRAMES, until=None):
    """'until': the game's frame the players let go of their controls at"""
    end = frames if until is None else START + until
    return [Device("ALICE", HOST + [f"{START} accept"] + play(1, end), frames, host_options),
            Device("BOB", JOIN + play(2, end), frames + AFTER, guest_options)]


def three(options=((), (), ()), frames=FRAMES, until=None):
    return two(options[0], options[1], frames, until) + [
        Device("CAROL", JOIN[:-1] + ["1190 accept"] + play(3, frames if until is None else START + until), frames + AFTER,
               options[2])]


def all_the_same(least):
    def check(run):
        names = list(run.results)
        for name in names[1:]:
            run.same(names[0], name, least)
    return check


@case("two")
def _():
    return two(), all_the_same(2400)


@case("three")
def _():
    return three(), all_the_same(2400)


@case("two_bad_network", {"delay": 0.02, "jitter": 0.02, "loss": 15.0})
def _():
    return two(), all_the_same(1500)


@case("three_bad_network", {"delay": 0.01, "jitter": 0.03, "loss": 10.0})
def _():
    return three(), all_the_same(1500)


@case("two_far_network", {"delay": 0.03, "jitter": 0.005, "loss": 1.0})
def _():
    # (60 ms there and back: more than the 3 frames a control waits, so the game runs slower, and still the same)
    return two(frames=PLAY + 1500), all_the_same(1000)


@case("diverged")
def _():
    def check(run):
        run.same("ALICE", "BOB", 900, 900)
        run.expect(run["ALICE"].last == run["BOB"].last == "off, problem: OUT OF STEP",
                   f"both say OUT OF STEP (ALICE: {run['ALICE'].last}; BOB: {run['BOB'].last})")
        run.expect(max(run["ALICE"].frames, run["BOB"].frames) < 960,
                   f"the game ended there ({run['ALICE'].frames} and {run['BOB'].frames} frames)")
    return two(guest_options=("--lan-at", "900:diverge"), frames=2900, until=960), check


@case("host_diverged_of_three")
def _():
    def check(run):
        run.same("BOB", "CAROL", 900)
        for name in run.results:
            run.expect(run[name].last == "off, problem: OUT OF STEP", f"{name} says OUT OF STEP ({run[name].last})")
    return three((("--lan-at", "900:diverge"), (), ()), 2900, 960), check


@case("host_leaves_room")
def _():
    def check(run):
        run.expect(run["BOB"].saw("in room") and run["BOB"].last == "off, problem: HOST GONE",
                   f"BOB, in the room, is told ({run['BOB'].last})")
    devices = two(frames=1950)
    devices[0].actions = HOST + [f"{START} back"]
    devices[1].actions = JOIN
    return devices, check


@case("host_quits_room")
def _():
    def check(run):
        run.expect(run["BOB"].saw("in room") and run["BOB"].last == "off, problem: HOST GONE",
                   f"BOB, in the room, is told after 3 seconds ({run['BOB'].last})")
    devices = two(frames=1950)
    devices[0].actions, devices[0].frames = HOST, 1450
    devices[1].actions = JOIN
    return devices, check


@case("guest_leaves_room")
def _():
    def check(run):
        run.expect(run["ALICE"].saw("BOB") and run["ALICE"].last == "in room (host), 1P ALICE (this)",
                   f"ALICE's room has it no more ({run['ALICE'].last})")
    devices = two(frames=1950)
    devices[0].actions = HOST
    devices[1].actions = JOIN + [f"{START} back"]
    return devices, check


@case("host_leaves_at_start")
def _():
    def check(run):
        run.expect(run["BOB"].last == "off, problem: HOST GONE", f"BOB is told ({run['BOB'].last})")
        run.expect(run["ALICE"].last == "off", f"ALICE is out ({run['ALICE'].last})")
    devices = two(("--lan-at", "0:leave"), frames=2400)
    for device in devices:
        device.actions = device.actions[:device.actions.index("740 down") + 5]
    devices[0].actions = HOST + [f"{START} accept"]
    devices[1].actions = JOIN
    return devices, check


@case("host_leaves_play")
def _():
    def check(run):
        run.same("ALICE", "BOB", 600)
        for name in ("BOB", "CAROL"):
            # (as its last state: the player still rolling and jumping for a second does not take the page from it)
            run.expect(run[name].last == "off, problem: HOST GONE", f"{name} is told ({run[name].last})")
            run.expect(run[name].frames < 640, f"{name}'s game ended ({run[name].frames} frames)")
    return three((("--lan-at", "600:leave"), (), ()), 2600, 660), check


@case("host_quits_play")
def _():
    def check(run):
        run.same("ALICE", "BOB", 600)
        run.expect(run["BOB"].saw("WAITING FOR ALICE"), "BOB sees WAITING FOR ALICE while it holds")
        run.expect(run["BOB"].last == "off, problem: HOST GONE", f"BOB is told ({run['BOB'].last})")
    return two(("--lan-at", "600:quit"), frames=2600, until=660), check


@case("guest_leaves_play")
def _():
    def check(run):
        run.same("ALICE", "CAROL", 1500)
        run.same("ALICE", "BOB", 595)
        run.expect(run["ALICE"].saw("BOB gone") and run["CAROL"].saw("BOB gone"), "ALICE and CAROL play on without BOB")
        run.expect(not run["ALICE"].saw("WAITING"), "ALICE never waited")
    return three(((), ("--lan-at", "600:leave"), ()), 3300), check


@case("guest_quits_play")
def _():
    def check(run):
        run.same("ALICE", "CAROL", 1300)
        run.expect(run["ALICE"].saw("WAITING FOR BOB") and run["CAROL"].saw("WAITING FOR BOB"),
                   "ALICE and CAROL see WAITING FOR BOB")
        run.expect(run["ALICE"].saw("BOB gone") and run["CAROL"].saw("BOB gone"), "then play on without BOB")
    return three(((), ("--lan-at", "600:quit"), ()), 3300), check


@case("guest_leaves_at_start")
def _():
    def check(run):
        run.same("ALICE", "CAROL", 1300)
        run.expect(run["ALICE"].saw("BOB gone"), "ALICE and CAROL play on without BOB")
    return three(((), ("--lan-at", "0:leave"), ()), 3300), check


@case("guest_stalls_and_returns")
def _():
    def check(run):
        run.same("ALICE", "BOB", 1500)
        run.expect(run["ALICE"].saw("WAITING FOR BOB"), "ALICE sees WAITING FOR BOB")
        run.expect(not run["ALICE"].saw("BOB gone"), "BOB back in the game within the 3 seconds")
    return two(guest_options=("--lan-at", "600:stall:2000"), frames=3300), check


@case("guest_stalls_too_long")
def _():
    def check(run):
        run.same("ALICE", "CAROL", 1300)
        run.expect(run["ALICE"].saw("BOB gone"), "ALICE and CAROL play on without BOB")
        run.expect(run["BOB"].saw("problem: HOST GONE") and not run["BOB"].last.startswith("playing"),
                   f"BOB, back after 6 seconds, is out ({run['BOB'].last})")
    return three(((), ("--lan-at", "600:stall:6000"), ()), 3300), check


@case("network_silent_and_back", {"silences": ((0, 10.0, 12.0),)})
def _():
    def check(run):
        run.same("ALICE", "BOB", 1500)
        run.expect(run["ALICE"].saw("WAITING FOR BOB") and run["BOB"].saw("WAITING FOR ALICE"),
                   "each sees WAITING FOR the other")
        run.expect(not run["ALICE"].saw("BOB gone"), "and the game goes on for both")
    return two(frames=3300), check


@case("network_silent_too_long", {"silences": ((0, 10.0, 16.0),)})
def _():
    def check(run):
        run.same("ALICE", "CAROL", 1300)
        run.expect(run["ALICE"].saw("BOB gone"), "ALICE and CAROL play on without BOB")
        run.expect(run["BOB"].saw("problem: HOST GONE"), f"BOB is out ({run['BOB'].last})")
    return three(frames=3300), check


@case("guest_starts_late")
def _():
    def check(run):
        run.same("ALICE", "BOB", 1500)
        run.same("ALICE", "CAROL", 1500)
        run.expect(run["ALICE"].saw("WAITING FOR BOB"), "ALICE waits for BOB")
    return three(((), ("--lan-at", "0:stall:2500"), ()), 3300), check


@case("order_and_names")
def _():
    def check(run):
        order = r"1P ALICE.*, 2P BOB.*, 3P CAROL"
        for name in run.results:
            run.expect(run[name].saw("in room.*" + order) and run[name].saw("playing.*" + order),
                       f"{name} lists ALICE, BOB, CAROL in the room and in the game")
        run.same("ALICE", "BOB", 500)
        run.same("ALICE", "CAROL", 500)
    return three(frames=2400), check


@case("four_devices")
def _():
    def check(run):
        names = list(run.results)
        playing = [name for name in names if run[name].saw("^playing")]
        run.expect(len(playing) == 3, f"three of the four play: {', '.join(playing) or 'none'}")
        out = [name for name in names if name not in playing]
        # (ROOM FULL when it got in before its list knew of the third; later, the list says 3 OF 3 and does not let it in)
        run.expect(len(out) == 1 and (run[out[0]].saw("ROOM FULL")
                                      or not run[out[0]].saw("in room") and run[out[0]].saw("3 OF 3")),
                   f"the other is told ({', '.join(name + ': ' + run[name].last for name in out)})")
        for name in playing[1:]:
            run.same(playing[0], name, 500)
    devices = [Device("ALICE", HOST + [f"{START} accept"], 2400)]
    for name in ("BOB", "CAROL", "DAVE"):
        devices.append(Device(name, JOIN, 2400))
    return devices, check


@case("host_starts_with_a_device_unheard")
def _():
    def check(run):
        run.expect(not run["ALICE"].saw("^playing"), f"START waits for every device heard ({run['ALICE'].last})")
    devices = two(frames=1950)
    devices[0].actions = HOST + [f"{START + 60} accept"]
    devices[1].actions, devices[1].frames = JOIN, START + 15    # (BOB's program ends: unheard, not yet off the list)
    return devices, check


# ---- a room with a code ----

CODE_LETTERS = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"
CODED_HOST = MENU + ["820 down", "835 down", "850 accept", "880 up", "895 up", "910 accept"]    # (ROOM CODE ON, HOST)
CODED_START = 3000


def write_code(code, begin, before=CODE_LETTERS[0] * 4):
    """CODE's controls: up and down to each letter from the one there, right to the next, accept"""
    lines, at = [], begin
    for place, letter in enumerate(code):
        steps = (CODE_LETTERS.index(letter) - CODE_LETTERS.index(before[place])) % len(CODE_LETTERS)
        name = "up" if steps <= len(CODE_LETTERS) // 2 else "down"
        for _ in range(min(steps, len(CODE_LETTERS) - steps)):
            lines.append(f"{at} {name}")
            at += 4
        if place + 1 < len(code):
            lines.append(f"{at} right")
            at += 4
    return lines + [f"{at + 4} accept"], at + 4


def room_code(folder):
    """The code ALICE's page shows, once her room is open"""
    until = time.perf_counter() + 60.0
    while time.perf_counter() < until:
        found = re.search(r"code ([A-Z2-9]{4})", (folder / "ALICE.log").read_text(errors="replace"))
        if found:
            return found.group(1)
        time.sleep(0.1)
    raise RuntimeError("no room code in ALICE's log")


def other_code(code):
    return CODE_LETTERS[(CODE_LETTERS.index(code[0]) + 1) % len(CODE_LETTERS)] + code[1:]


@case("code", {"delay": 0.005, "jitter": 0.005, "loss": 5.0})
def _():
    # BOB writes the code; CAROL a wrong one, then goes back in and puts its one letter right
    def right(folder):
        return JOIN + write_code(room_code(folder), 1200)[0] + play(2, 9999, 2300)

    def wrong_first(folder):
        code = room_code(folder)
        lines, at = write_code(other_code(code), 1200)
        # (WRONG CODE goes back to MULTIPLAYER on HOST: JOIN again, the room, the letter)
        again = [f"{at + 60} down", f"{at + 80} accept", f"{at + 230} accept"]
        return JOIN + lines + again + write_code(code, at + 260, other_code(code))[0] + play(3, 9999, 2500)

    def check(run):
        run.expect(run["BOB"].saw(r"searching, \[ALICE .* CODE\]"), "JOIN's list says the room asks for a code")
        run.expect(run["CAROL"].saw("problem: WRONG CODE"), "CAROL's wrong code is refused")
        run.expect(not run["BOB"].saw("WRONG CODE"), "BOB's right one is not")
        run.expect(run["ALICE"].saw("in room.*2P BOB, 3P CAROL"), "BOB and then CAROL are in the room")
        run.same("ALICE", "BOB", 1000)
        run.same("ALICE", "CAROL", 1000)
    frames = CODED_START + 1400
    return [Device("ALICE", CODED_HOST + [f"{CODED_START} accept"] + play(1, frames, CODED_START + 90), frames),
            Device("BOB", None, frames + AFTER, until=right), Device("CAROL", None, frames + AFTER, until=wrong_first)], check


@case("second_game")
def _():
    # The host leaves its first game; the three make another, its state not the first one's leavings
    def check(run):
        for name in ("BOB", "CAROL"):
            games = max(game for game, _ in run[name].hashes) + 1
            run.expect(games == 2, f"{name} played {games} games")
            run.same("ALICE", name, 1200)
    devices = three((("--lan-at", "300:leave"), (), ()), 3900, 360)
    devices[0].actions += ["2100 accept", "2700 accept"] + play(4, 3900, 2790)
    devices[1].actions += ["2130 down", "2160 accept", "2400 accept"] + play(5, 3900, 2790)
    devices[2].actions += ["2130 down", "2160 accept", "2440 accept"] + play(6, 3900, 2790)
    return devices, check


@case("game_over", {"delay": 0.01, "jitter": 0.005, "loss": 3.0})
def _():
    # The host's OPTIONS changed before it hosts, VITALITY 1 and CONTINUES 0; the players join and then touch nothing (3
    # minutes till the lava takes them): the game over ends the game for both at the same frame, back on MULTIPLAYER with
    # nothing wrong
    def check(run):
        run.same("ALICE", "BOB", 600)
        run.expect(run["ALICE"].frames == run["BOB"].frames < 10900,
                   f"the game is over for both at once ({run['ALICE'].frames} and {run['BOB'].frames} frames)")
        for name in run.results:
            run.expect(run[name].last == "off", f"{name} ends out of the room with no problem ({run[name].last})")
    options = ["700 start 4", "740 down", "760 down", "780 down", "800 accept"]
    options += [f"{at} {what}" for at, what in ((830, "down"), (850, "left"), (870, "down"), (900, "left"), (920, "left"), (940, "left"),
                                                (970, "back"), (1010, "up"), (1040, "accept"), (1090, "accept"))]
    join = MENU + ["840 down", "870 accept", "1300 accept"]
    joining = [f"{frame} {'start' if frame % 2 else 'jump'} 3" for frame in range(PLAY, PLAY + 400, 45)]
    return [Device("ALICE", options + [f"{START} accept"] + joining, 12500), Device("BOB", join + joining, 12500)], check


# ---- what the devices have of their own ----

@case("local_settings")
def _():
    # WIDE, the video drawn or not, its threads: a device's own, and not the game's
    devices = three(((), ("--wide", "--video-hashes", "bob.video"), ("--video-hashes", "carol.video")))
    devices[2].environment = {"SEGASONIC_VIDEO_WORKERS": "4"}
    return devices, all_the_same(2000)


@case("wide_host")
def _():
    # The host's WIDE is the game's: its guest, not wide, plays it wide too
    return two(("--wide",)), all_the_same(2000)


def changed_assets(folder, options):
    """BOB's assets: the pack with one byte of the program ROM's data changed, as a player's own copy could be"""
    pack = bytearray(options.assets.read_bytes())
    at, assets = 28, struct.unpack_from("<I", pack, 12)[0]    # (tools/make_pack.py's version 3)
    for _ in range(assets):
        kind, region, name_size, _, size = struct.unpack_from("<BBHII", pack, at)
        name = pack[at + 12:at + 12 + name_size].decode()
        at += 12 + name_size
        if name == "stage_01_02_11_12_section_speeds":
            pack[at + 1] ^= 1
            (folder / "changed.assets").write_bytes(pack)
            return
        at += 1 if kind == 1 else size
    raise RuntimeError("no such asset")


@case("other_data")
def _():
    # A device whose game's data are not the host's does not get into its game, and says why; the host plays with the rest
    def check(run):
        run.expect(run["BOB"].last == "off, problem: NOT THE SAME GAME DATA AS THE HOST",
                   f"BOB is told ({run['BOB'].last})")
        run.expect(not run["BOB"].saw("^playing"), "BOB plays no game")
        run.same("ALICE", "CAROL", 500)
    devices = three(((), ("--assets", "changed.assets"), ()), 2600, 0)
    devices[0].actions += play(1, 2600)
    devices[2].actions += play(3, 2600)
    devices[1].before = changed_assets
    return devices, check


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("cases", nargs="*")
    parser.add_argument("--exe", type=Path)
    parser.add_argument("--assets", type=Path)
    parser.add_argument("--out", type=Path, default=ROOT / "build" / "lan_check")
    parser.add_argument("--jobs", type=int, default=5)
    parser.add_argument("--list", action="store_true")
    options = parser.parse_args()
    if options.list:
        print("\n".join(CASES))
        return 0
    if not options.exe:
        found = [ROOT / "build" / "bin" / name for name in ("segasonic_console_headless.exe", "segasonic_console_headless")]
        options.exe = next((path for path in found if path.exists()), found[0])
    options.exe = options.exe.resolve()
    options.assets = (options.assets or options.exe.parent / "segasonic.assets").resolve()
    options.out = options.out.resolve()
    unknown = [name for name in options.cases if name not in CASES]
    if unknown:
        parser.error(f"no such case: {', '.join(unknown)}")
    chosen = options.cases or list(CASES)
    # (each case's ports: none the game's own 27760, so that a game played on this network is not in it)
    with ThreadPoolExecutor(options.jobs) as pool:
        def one(numbered):
            index, name = numbered
            made = CASES[name][0]()
            return run_case(name, lambda: made[0], made[1], options, 28000 + 20 * index, CASES[name][1])
        right = list(pool.map(one, enumerate(chosen)))
    print(f"{sum(right)} of {len(right)} right")
    return 0 if all(right) else 1


if __name__ == "__main__":
    sys.exit(main())
